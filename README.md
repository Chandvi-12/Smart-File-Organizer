# Smart File Organizer (C++ & Qt)

A robust, cross-platform C++/Qt application designed to automatically manage files in a directory and safely handle duplicate files.

## Features Let’s Check The Boxes 
- **Automated Organization**: Scans the selected folder and classifies files into `Images`, `Documents`, `Videos`, `Audio`, `Archives`, and `Programs` based on extensions.
- **Deep Duplicate Scan**: Uses recursive directory traversal and **SHA-256 Hashing** (`QCryptographicHash`) to ensure 100% duplicate accuracy—avoiding accidental data loss from name-only matching.
- **Safety First (Moving vs Deleting)**: Rather than instantly deleting data, duplicates are seamlessly moved to a designated `Duplicates` folder so you can review them.
- **Responsive GUI**: Built directly within code via Qt Widgets (`QMainWindow`, `QFileDialog`, `QProgressBar`), making for an easy-on-the-eyes experience without needing massive UI designer blobs.

## Setup in Visual Studio

This project does not contain a `.sln` because it is built dynamically using CMake, which Visual Studio fully supports as a first-class feature!

1. **Verify Prerequisites**: 
   - You must have **Visual Studio** (2019 or 2022) with the **"Desktop development with C++"** and **"C++ CMake tools for Windows"** workloads installed.
   - You must have **Qt 6** (or Qt 5) installed on your system.
2. **Open the Project Directory**:
   - Open Visual Studio.
   - In the startup screen select `Open a local folder` OR go to `File -> Open -> Folder...` and select the `Smart File Organizer` folder.
   - Visual Studio will read the `CMakeLists.txt` file and begin configuring.
3. **Point CMake to Qt**:
   - If Visual Studio throws an error that `Qt6` is not found, you just need to tell it where Qt is installed!
   - Open **CMake Settings** in VS by right-clicking `CMakeLists.txt` -> `CMake settings for SmartFileOrganizer`.
   - Add a CMake variable named `CMAKE_PREFIX_PATH`.
   - Set its value to your Qt build directory (for example: `C:\Qt\6.5.0\msvc2019_64`).
   - Save `CMakeSettings.json` and watch CMake succeed!
4. **Build and Run**:
   - At the top bar of Visual Studio, set your startup item to **`SmartFileOrganizer.exe`**.
   - Click the green **Play** button!

## Theory References (For Viva)

* **Directory Traversal**: We iterate file structures dynamically via `QDir` and `QDirIterator` to find scattered files.
* **Hashing**: The `QCryptographicHash` class powers the duplicate scanner to map exact byte sizes into standard SHA-256 keys. If two `QByteArray` hashes match in our `QMap`, it's an exact duplicate.
* **Event Loop & Concurrency**: We utilize `QCoreApplication::processEvents()` in loops so the window remains responsive while processing large gigabytes of directories, displaying real-time UI logging.
