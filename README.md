# LibraNova | Windows launch guide

Start with the extracted folder containing server.js, backend, frontend and .vscode.
Use a writable location such as D:\LibraNova. The new catalogue starts empty.

## 1. Check your tools

You need Windows x64, MSYS2 UCRT64 GCC and Node.js (20 or newer recommended).
There are no npm packages. Microsoft C/C++ for VS Code is optional for editor hints.

Open **MSYS2 UCRT64** from Start. If GCC is already installed, check it first.

    which gcc
    gcc --version

If missing, run the following updates. If the window closes during an update, reopen UCRT64 and repeat the first command before continuing.

    pacman -Syu
    pacman -S --needed mingw-w64-ucrt-x86_64-gcc

The expected compiler is /ucrt64/bin/gcc. In VS Code's PowerShell terminal run
`node --version`. If missing, install the Windows LTS installer from https://nodejs.org/ and restart VS Code.

## 2. Start in VS Code

1. Choose File → Open Folder and select the folder containing server.js.
2. Press **Ctrl+Shift+B**. The default Run LibraNova task compiles C first and starts Node. If prompted, choose Run LibraNova.
3. Keep the terminal open. Visit **http://127.0.0.1:8765/** in your browser.
4. Stop with Ctrl+C in the task terminal or use Terminal → Terminate Task. Stop before rebuilding.

The tasks assume C:\msys64. If installed elsewhere, adjust both .vscode JSON files.
Use the exact address above. Live Server and opening index.html directly bypass the adapter.

## Manual commands

In MSYS2 **UCRT64**, change the first line to your project location.

    cd /d/LibraNova
    gcc -std=c11 -Wall -Wextra -pedantic -g backend/main.c -o libranova.exe
    node server.js

If Node is unavailable in UCRT64, use the following in VS Code **PowerShell** from the project folder.

    $env:Path = "C:\msys64\ucrt64\bin;$env:Path"
    gcc --version
    node --version
    gcc -std=c11 -Wall -Wextra -pedantic -g backend/main.c -o libranova.exe
    node server.js

For the original console menu, stop Node and run .\libranova.exe in PowerShell
or ./libranova.exe in UCRT64. Run from the same project folder every time.
If port 8765 is busy, stop the previous server before restarting.

## 3. Try it

1. Choose Add media. Enter a title and creator, choose Books, Physical and 2 copies. Save.
2. Add a movie, a digital song and a game. Type Podcasts in Category to create a custom group.
3. Search the catalogue by title, creator or category. Filter to Podcasts. Edit a title.
4. Under Members register a test reader. In Transactions select the book and Physical loan. Availability becomes 1/2. Return restores 2/2.
5. Use Digital access for the song. Choose End access to free the licence. Dates are reminders only.
6. Remove a record without open transactions. Check Reports, restart and verify your changes.

## How the project works

The dark HTML/CSS/JS interface uses fetch. Node serves the files and passes one request at a time to the C executable. C uses Media, Member and Loan structs, fixed character arrays, loops and binary file operations. The list command prints tab-separated rows that Node converts to JSON. Edits preserve borrowed quantities. Media type stays fixed during edits. Removal marks a record inactive and keeps its ID.

Use one local instance at a time. Back up the entire data folder with the program stopped.
The three .dat files hold catalogue details, members and loans. There is no media streaming or automatic import of old browser demo records. Keep real personal data out of class demonstrations. Binary files depend on the compiler's struct layout. A crash between two file writes can leave inconsistent records.

## Test scope

Verified on Linux with GCC and Node.js. Tests cover the four media groups and a custom category, validation, edits, unavailable items, member registration, checkout, return, digital closure, removal and restart. A Node test runs the frontend JavaScript against the real HTTP server with simulated controls, including search, filtering and escaped text. Windows, VS Code task execution and visual browser interaction remain unverified.

Optional repeat test with Python 3, GCC and Node on PATH, server stopped, from the project root in PowerShell:

    py -3 tests/check.py

The test builds in a temporary folder and leaves your catalogue alone.
