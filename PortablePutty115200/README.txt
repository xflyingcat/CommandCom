========================================================================
   PORTABLE PuTTY CONFIGURATION KIT FOR CommandCom
========================================================================

This archive contains a pre-configured, portable version of PuTTY designed 
specifically for seamless communication with the CommandCom CLI library.

It is pre-configured with:
- 115200 Baud Rate
- Local Echo: FORCE ON
- Local Line Editing: FORCE ON

------------------------------------------------------------------------
 ARCHIVE STRUCTURE
------------------------------------------------------------------------
* cons.bat     - The startup script that injects your COM port and opens terminal.
* puttyd.exe   - Portable PuTTY executable (registry-free version).
* sessions/    - Directory containing ready-to-use session profiles.

------------------------------------------------------------------------
 HOW TO RUN (IN 1 CLICK)
------------------------------------------------------------------------
1. Connect your Arduino / MCU board to the PC.
2. Open Windows Device Manager and check your COM port number (e.g., COM45).
3. Open "cons.bat" in any text editor (Notepad, VS Code, etc.).
4. Change the line "SET COM_PORT=COM45" to match your actual port:
   Example: SET COM_PORT=COM3
5. Save the file and double-click "cons.bat".

The pre-configured console will instantly open, bypassing all setup windows!

------------------------------------------------------------------------
 LICENSING
------------------------------------------------------------------------
* puttyd.exe is based on PuTTY software, developed by Simon Tatham.
* PuTTY is free and open-source software distributed under the MIT License.
* See LICENSE.txt inside this folder for the full copyright notice.
========================================================================
