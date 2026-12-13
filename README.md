# HRDPTT

HRDPTT is a Windows DLL that bridges MMHAMSOFT applications (MMTTY, MMSSTV, and MMVARI) with Ham Radio Deluxe. It allows MMTTY/MMSSTV/MMVARI to key the transceiver (PTT) via Ham Radio Deluxe and read the transceiver's current frequency.

I originally wrote HRDPTT almost 20 years ago and had largely forgotten how it worked. 

Recently, I received a report that it had become incompatible with the
latest Ham Radio Deluxe v6.10.0.290: when the user pressed TX in MMTTY,
Ham Radio Deluxe crashed. HRDPTT originally used DDE (Dynamic Data
Exchange) and was ported to a TCP socket connection in 2008, but current
versions of Ham Radio Deluxe speak a newer protocol on that connection,
and the old plain-text commands no longer work.

I have now updated HRDPTT for the current Ham Radio Deluxe protocol, and
confirmed that PTT and frequency display work again with MMTTY. The fix
has also been confirmed by Frank PD3F, who reported that Ham Radio
Deluxe no longer crashes. Thank you very much, Frank. In addition, I have published the source code
on GitHub for anyone interested.
## How It Works

HRDPTT is loaded by MMHAMSOFT programs (`MMTTY`, `MMSSTV`, `MMVARI`) through their custom radio command plugin interface (`*.mmr`). It connects to Ham Radio Deluxe's IP Server on the same PC (`127.0.0.1`, TCP port `7809`) and forwards PTT on/off commands and frequency queries.

> **Note:** Only PTT control and frequency polling are supported.

## Requirements

- Windows
- MMTTY, MMSSTV, or MMVARI
- Ham Radio Deluxe with the **IP Server** enabled (tested with Ham Radio Deluxe v6.10.0.290 and MMTTY in December 2026)

## Installation

The steps below use **MMSSTV** as an example; for **MMTTY** (or **MMVARI**), substitute the corresponding executable and menu names.

1. Copy `HRDPTT.mmr` into the folder where `MMSSTV.EXE` is installed.
2. Open **Option** and select **Setup MMSSTV**.
3. Switch to the **TX** tab.
4. Click **Radio command** in the **PTT** pane.
5. In the **Port** drop-down list, select **HRDPTT**.
   - If `HRDPTT` does not appear in the list, verify that `HRDPTT.mmr` is placed in the same folder as `MMSSTV.EXE`.
6. Click **OK** to return to the main window.

## Usage

Start Ham Radio Deluxe (with the IP Server running) and launch MMSSTV or MMTTY. You can now key the transceiver via Ham Radio Deluxe, and the transceiver's frequency will be displayed in the MMHAMSOFT application.

## Uninstalling

Delete `HRDPTT.mmr` from the MMTTY/MMSSTV/MMVARI installation folder.

## Building from Source

1. Open [HRDPTT.sln](HRDPTT.sln) in Visual Studio Community 2026.
2. Select the `Release | Win32` configuration and build the solution (outputs `Release\HRDPTT.dll`).
3. Rename `HRDPTT.dll` to `HRDPTT.mmr` and copy it into your MMTTY/MMSSTV/MMVARI folder.

## Version History

| Version | Date | Notes |
| --- | --- | --- |
| 0.60 | December 8, 2026 | Updated for Ham Radio Deluxe v6.10.0.290 (HRD v6 framed TCP protocol) and Visual Studio 2026 |
| 0.53 | July 29, 2006 | Fixed unstable behavior with MMSSTV |
| 0.52 | May 11, 2005 | Fixed an MMSSTV timing issue |
| 0.5 | January 19, 2005 | Bug fix |
| 0.4 | January 4, 2005 | Rewrote the codebase in Visual C++ 6.0 |
| 0.1 | September 14, 2004 | Initial version, written in Borland C++ Builder |
