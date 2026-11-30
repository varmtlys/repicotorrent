#include "updateinstaller.hpp"

#include <filesystem>
#include <memory>
#include <sstream>
#include <vector>

#include <boost/log/trivial.hpp>
#include <fmt/format.h>
#include <fmt/xchar.h>
#include <libtorrent/hasher.hpp>
#include <wx/mstream.h>
#include <wx/progdlg.h>
#include <wx/utils.h>
#include <wx/wfstream.h>
#include <wx/wx.h>
#include <wx/zipstrm.h>

#include "core/utils.hpp"
#include "http/httpclient.hpp"
#include "ui/translator.hpp"

namespace fs = std::filesystem;
using pt::UpdateInstaller;

static fs::path AppDir()
{
    wchar_t exe[MAX_PATH];
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    return fs::path(exe).parent_path();
}

static void Fail(wxFrame* frame, wxProgressDialog* progress, std::string const& reason)
{
    BOOST_LOG_TRIVIAL(error) << "Update failed: " << reason;
    progress->Destroy();

    wxMessageBox(
        fmt::format(i18n("update_failed"), wxString::FromUTF8(reason).ToStdWstring()),
        "RePicoTorrent",
        wxOK | wxICON_ERROR,
        frame);
}

// Writes every file of the zip's top folder as <app dir>/<file>.new, then
// swaps them in: the current file becomes <file>.old (a running exe or a
// loaded DLL can be renamed, not overwritten). Returns an error or "".
static std::string Apply(std::string const& zipData)
{
    fs::path const dir = AppDir();

    wxMemoryInputStream mem(zipData.data(), zipData.size());
    wxZipInputStream zip(mem);
    std::vector<fs::path> files;

    for (std::unique_ptr<wxZipEntry> entry(zip.GetNextEntry()); entry; entry.reset(zip.GetNextEntry()))
    {
        if (entry->IsDir()) { continue; }

        // RePicoTorrent-<version>-<arch>/<file> -> <file>
        fs::path name(entry->GetName(wxPATH_UNIX).ToStdWstring());
        fs::path rel;

        for (auto it = std::next(name.begin()); it != name.end(); ++it) { rel /= *it; }

        if (rel.empty()) { continue; }

        for (auto const& part : rel)
        {
            if (part == "..") { return "unexpected path in the archive: " + name.u8string(); }
        }

        fs::path target = dir / rel;
        std::error_code ec;
        fs::create_directories(target.parent_path(), ec);

        wxFileOutputStream out(target.wstring() + L".new");

        if (!out.IsOk() || !out.Write(zip).IsOk() || !out.Close())
        {
            return "could not write " + target.u8string() + ".new";
        }

        files.push_back(target);
    }

    if (files.empty()) { return "the archive is empty"; }

    for (auto const& target : files)
    {
        std::error_code ec;
        fs::path old = target.wstring() + L".old";

        fs::remove(old, ec);
        if (fs::exists(target)) { fs::rename(target, old, ec); }
        if (!ec) { fs::rename(target.wstring() + L".new", target, ec); }
        if (ec) { return "could not replace " + target.u8string() + ": " + ec.message(); }
    }

    return {};
}

// "HTTP 404", or "network error 12029" for a negative status (WinHTTP error,
// see HttpClient).
static std::string describe(int status)
{
    if (status >= 0) { return "HTTP " + std::to_string(status); }

    // The text of a WinHTTP error comes from winhttp.dll.
    std::string text = "WinHTTP " + std::to_string(-status);
    wchar_t buf[256];
    DWORD const len = FormatMessageW(FORMAT_MESSAGE_FROM_HMODULE | FORMAT_MESSAGE_IGNORE_INSERTS,
        GetModuleHandleW(L"winhttp.dll"), static_cast<DWORD>(-status), 0, buf, 256, nullptr);

    if (len > 0)
    {
        std::wstring msg(buf, len);
        while (!msg.empty() && (msg.back() == L'\r' || msg.back() == L'\n' || msg.back() == L'.')) { msg.pop_back(); }
        text += ": " + wxString(msg).ToStdString(wxConvUTF8);
    }

    return text;
}

// One more try on a network error: the release files come from another host
// (release-assets.githubusercontent.com) than the update check.
static void get(pt::Http::HttpClient* http, std::string const& url, std::function<void(int, std::string const&)> const& done,
    pt::Http::HttpClient::ProgressCallback const& progress = nullptr, bool retry = true)
{
    http->Get(url, [=](int status, std::string const& body)
    {
        if (status <= 0 && retry)
        {
            BOOST_LOG_TRIVIAL(info) << "Retrying " << url;
            return get(http, url, done, progress, false);
        }

        done(status, body);
    }, progress);
}

void UpdateInstaller::Install(wxFrame* frame, std::string const& zipUrl, std::string const& sumsUrl)
{
    BOOST_LOG_TRIVIAL(info) << "Installing update from " << zipUrl;

    std::string const zipName = zipUrl.substr(zipUrl.find_last_of('/') + 1);
    // Outlives the requests: a client released from inside its own
    // response callback would be destroyed while handling that event.
    static Http::HttpClient* http = new Http::HttpClient();

    // Scaled to 1000 steps: the range is an int and the zip size may not be.
    auto progress = new wxProgressDialog(
        "RePicoTorrent",
        fmt::format(i18n("update_downloading"), L"0", L"?"),
        1000,
        frame,
        wxPD_APP_MODAL | wxPD_AUTO_HIDE);

    get(http, sumsUrl, [=](int status, std::string const& sums)
    {
        if (status != 200)
        {
            return Fail(frame, progress, "could not download SHA256SUMS.txt (" + describe(status) + ")");
        }

        std::string expected = FindChecksum(sums, zipName);

        if (expected.empty())
        {
            return Fail(frame, progress, "no checksum for " + zipName + " in SHA256SUMS.txt");
        }

        auto onProgress = [=](int64_t received, int64_t total)
        {
            std::wstring const message = fmt::format(
                i18n("update_downloading"),
                Utils::toHumanFileSize(received),
                total > 0 ? Utils::toHumanFileSize(total) : L"?");

            if (total > 0) { progress->Update(static_cast<int>(std::min<int64_t>(999, received * 1000 / total)), message); }
            else { progress->Pulse(message); }
        };

        get(http, zipUrl, [=](int status, std::string const& zipData)
        {
            if (status != 200 || zipData.empty())
            {
                return Fail(frame, progress, "could not download " + zipName + " (" + describe(status) + ")");
            }

            progress->Update(999, i18n("update_installing"));

            libtorrent::hasher256 hasher;
            hasher.update(zipData.data(), static_cast<int>(zipData.size()));
            std::stringstream actual;
            actual << hasher.final();

            if (actual.str() != expected)
            {
                return Fail(frame, progress, "checksum mismatch for " + zipName);
            }

            if (std::string error = Apply(zipData); !error.empty())
            {
                return Fail(frame, progress, error);
            }

            BOOST_LOG_TRIVIAL(info) << "Update installed, restarting";

            // The new instance waits for this one to save its state and exit.
            wchar_t exe[MAX_PATH];
            GetModuleFileNameW(nullptr, exe, MAX_PATH);
            wxExecute(fmt::format(L"\"{}\" --wait-for-pid={}", exe, GetCurrentProcessId()), wxEXEC_ASYNC);

            progress->Destroy();
            frame->Close(true);
        }, onProgress);
    });
}

void UpdateInstaller::CleanUp()
{
    std::error_code ec;

    for (auto const& entry : fs::directory_iterator(AppDir(), ec))
    {
        if (entry.path().extension() == ".old" || entry.path().extension() == ".new")
        {
            fs::remove(entry.path(), ec);
        }
    }
}
