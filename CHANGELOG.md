# Changelog

Versions follow [Semantic Versioning](https://semver.org). A release is a
`vX.Y.Z` tag; its notes are the matching section below.

## 0.28.2

### Fixed

- **Help > Check for update** showed nothing while it checked, and nothing
  at all when the check failed. A **Checking for updates…** window now
  shows while it runs, and a failed check says why, with the Windows text
  of the network error.
- **Download and install** said "no checksum" when the checksum file could
  not be downloaded at all. It now says that the download failed and why,
  tries once more, and the log names the address that failed. Downloads go
  through the proxy set in the Windows settings.

## 0.28.1

### Fixed

- **Force recheck** on several torrents checked them all at once when they
  were started with **Resume (force)**. They now wait in line, one at a
  time (Preferences > Advanced, `active_checking`), and show **Queued for
  checking** meanwhile. Afterwards each one goes back to how it was.
- A torrent waiting in the download queue was left paused after a recheck.
- The update check ran only when the program started, so a copy running in
  the notification area never heard of a new release. It now checks every
  six hours as well, and shows the offer in its own window when the main
  window is hidden.

## 0.28.0

### New

- **Preferences > General** can make RePicoTorrent open `.torrent` files
  and magnet links. The program is registered for the current user only
  and shows up in **Open with** and in the Windows Default apps settings.
  If another program was already picked there, RePicoTorrent offers to
  open those settings, because Windows does not let programs change that
  choice themselves.
- Torrent list columns **Upload GB/hour** and **Upload GB/day**: all the
  uploaded data divided by the time the torrent has been running,
  downloading or seeding.
- **Download order** in the torrent menu and the Add torrent dialog:
  normal (rarest pieces first), sequential, each file sequentially (every
  file from its start, the files side by side), first and last pieces of
  every file first, or first and last pieces and then sequentially. It is
  kept across restarts.
- When the save folder or the drive of a torrent goes away (a USB drive, a
  network share), the torrent stops and shows **Files not found** instead
  of downloading everything again into an empty folder. Once the data is
  back, it goes on without a recheck. The notification area tells about
  both.
- The notification area icon shows the download and upload rates and the
  session totals in its tooltip.

### Fixed

- The Files tab and the file list of the Add torrent dialog could not be
  sorted. Sizes now sort by size, names the way Explorer sorts them, and
  folders stay on top.
- Pad files of v2 and hybrid torrents showed in the Files tab as a `.pad`
  folder.
- A tier that is not a number in Add tracker, a number too large for the
  filter console, or a qBittorrent folder that cannot be read made the
  program crash.
- Pending magnet links being looked up were written to the database on
  exit as if they were torrents.
- A torrent removed right after it finished could crash the program when
  the "torrent finished" notification was shown.

### Changed

- **Download and install** in the update dialog shows how much of the
  update has been downloaded, then installs it and restarts the program.
- A click on the notification area icon hides the window there when it is
  on screen and brings it back when it is not.
- Space pauses the selected torrents, or resumes them when all of them are
  paused or stopped by an error.

## 0.27.0

### New

- **File > Import from PicoTorrent** adds the torrents of a PicoTorrent
  database (`PicoTorrent.sqlite`) with their progress, save paths and
  labels; labels missing here are created. The database is only read.
- Documentation with screenshots in every language of the program:
  [DOC.md](DOC.md). **Help > View help** (F1) and the Create torrent dialog
  open it in the current language.

### Fixed

- Check marks were black on black in the dark theme.

### Changed

- The link to the old PicoTorrent documentation site is gone from the
  preferences.
- The **Downloaded** column counts only files that are downloaded in full;
  pieces of unfinished files no longer add to it. The total traffic is
  still under **Total download** in the details.

## 0.26.3

### Changed

- The About box shows the copyright up to the year of the build and
  names RePicoTorrent's contributors next to PicoTorrent's.
- LICENSE and README credit the RePicoTorrent authors; the README
  describes the current features, updates, moving from PicoTorrent or
  qBittorrent, and what the program connects to.

## 0.26.2

### Changed

- New icon: the drop in purple, inside an update ring.
- The client identifies as RePicoTorrent: peer id `-RP0262-`, user agent
  `RePicoTorrent/0.26.2` (was PicoTorrent's `-PI`). Private trackers with
  a client whitelist may not know it yet.
- The window title shows the version.
- Sizes (KB, MB, GB) follow the language picked in the program instead
  of the Windows language.
- Copies in different folders run side by side, each with its own
  single instance.
- The database is now `RePicoTorrent.sqlite`. An existing
  `PicoTorrent.sqlite` next to the exe is renamed on the first start, so
  moving from PicoTorrent is just copying it into the RePicoTorrent
  folder. Log files are named `RePicoTorrent.<date>.log`.

## 0.26.1

### Downloads

- `RePicoTorrent-0.26.1-x64.zip` for 64-bit Windows 10/11.
- `RePicoTorrent-0.26.1-x86.zip` for 32-bit Windows.
- `RePicoTorrent-0.26.1-arm64.zip` for Windows on ARM (new). This build
  has no crash dump handler: the bundled Crashpad does not support ARM64.

### New

- Updates install from the app: when a new release is out, **Download
  and install** fetches the zip for your Windows from GitHub, checks it
  against `SHA256SUMS.txt`, replaces the program files and restarts.
  Settings and torrents are kept. Replaced files stay as `*.old` until
  the next start.
- Native Windows on ARM64 build.

### Fixed

- The Russian "new version available" title showed `{0}` instead of the
  version.
- Restarting after a settings change failed when the program folder had
  a space in its path.

## 0.26.0

The first RePicoTorrent release: PicoTorrent 0.25 restarted on
libtorrent 2.1.

### Downloads

- `RePicoTorrent-0.26.0-x64.zip` for 64-bit Windows 10/11, including
  Windows on ARM through its built-in x64 emulation.
- `RePicoTorrent-0.26.0-x86.zip` for 32-bit Windows.

Unpack and run `RePicoTorrent.exe`. The build is portable: settings and
torrents are kept next to the exe, and the Visual C++ runtime is included.
`SHA256SUMS.txt` lists the checksums of the archives.

### Moving from PicoTorrent

- Copy `PicoTorrent.sqlite` from your PicoTorrent folder next to
  `RePicoTorrent.exe`. Torrents, settings and labels are picked up as they
  are.
- To bring torrents over from qBittorrent, use **File > Import from
  qBittorrent**. Progress, trackers, upload/download counters, save paths
  and comments are kept, and qBittorrent's own files are only read. Do not
  seed the same torrents from both clients at the same time.
- Trackers still see the client as PicoTorrent (`PicoTorrent/0.26.0`,
  peer id `-PI0260-`), so client whitelists keep working.

### New

- Import from qBittorrent.
- Torrent list: state icons, separate size, downloaded, download rate,
  uploaded and upload rate columns, a percent done column, and separate
  seeds, peers and leechers columns shown as connected (in swarm).
- Peers tab: country (DB-IP Lite), seed/leecher, downloaded and uploaded
  columns, and flags spelled out in words.
- Files tab: percent done, folder totals, double click opens a file.
- Comments with a link open it in the browser.
- v1 and v2 info hashes of hybrid torrents are both shown.
- Status bar: totals downloaded and uploaded since start.
- Dark theme reworked: menus, tabs, lists and progress bars.
- WebTorrent option (off by default).
- Update checks against the RePicoTorrent releases on GitHub.

### Changed

- libtorrent 2.1.1, Boost 1.92, OpenSSL 3.6.
- DHT hardened by default (BEP 42, BEP 43), IPv6 listening next to IPv4,
  a working DHT bootstrap node.
- Crash dumps are written locally only and never uploaded.

### Fixed

- Torrent comments disappearing after a restart.
- Crashes on startup with databases from older releases, on exporting v2
  and hybrid torrents, and with missing settings.
- Lost resume data when libtorrent's alert queue overflowed.
- Hybrid torrents found twice (v1 and v2) failing both copies.
- Exported and stored magnet links without trackers.
- Torrents created without their trackers.
- Details tabs staying empty after switching tabs on an idle torrent.
- DDE errors when starting while another instance was still closing.
- Lag when scrolling lists with a fast mouse wheel.
