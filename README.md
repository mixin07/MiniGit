# Mini Git - Simplified Version Control System in C++

## 🎯 Project Complete ✅

Mini Git is a beginner-to-intermediate C++ systems programming project that implements core Git concepts in a simplified, educational way. All **7 core features** are fully implemented and tested.

---

## ✨ Features Implemented (All Working)

### 1. **`mygit init`** ✅
- Initializes a new repository  
- Creates `.mygit/` directory structure: `objects/commits/`, `objects/files/`, `staging/`, config files
- Sets up initial state (empty HEAD, index)

### 2. **`mygit add <filename>`** ✅
- Stages files for commit
- Computes file hash (for change detection)
- Stores file in staging area
- Updates index.txt with filename→hash mapping

### 3. **`mygit commit "<message>"`** ✅
- Creates immutable commit snapshots
- Stores file content snapshots in `.mygit/objects/files/`
- Generates commit ID based on message + timestamp + files
- Maintains parent commit reference for history chain
- Clears staging area after commit

### 4. **`mygit log`** ✅
- Displays full commit history
- Shows message, timestamp, commit ID  
- Walks backward through parent commits
- Displays commits in reverse chronological order

### 5. **`mygit status`** ✅
- Shows repository state
- Displays staged files (if any)
- Lists untracked files (never committed or staged)
- Correctly tracks files across entire commit history

### 6. **`mygit diff <filename>`** ✅
- Shows line-by-line differences
- Compares working file vs. committed version
- Simple diff algorithm: shows removed (-) and added (+) lines
- Retrieves old file content from snapshots

### 7. **`mygit checkout <commit_id>`** ✅
- Restores files from a previous commit
- Updates HEAD to target commit
- Retrieves file content from `.mygit/objects/files/`
- Updates working directory with historical content

---

## 🏗️ Architecture & Design

### Module Breakdown

| File | Responsibility |
|------|---|
| **Repository** | Main orchestrator; implements all 7 commands |
| **Commit** | Represents immutable snapshots; save/load from disk |
| **StagingArea** | Manages temporary file holding area; index tracking |
| **FileUtils** | Low-level file I/O, hashing, path handling |
| **DiffEngine** | Line-by-line file comparison |
| **CommandParser** | CLI argument parsing and validation |
| **main.cpp** | Entry point and command dispatch |

### Storage Structure

```
.mygit/
 ├── objects/
 │   ├── commits/          ← Commit metadata files
 │   │   ├── <commit_id_1>
 │   │   ├── <commit_id_2>
 │   │   └── ...
 │   └── files/            ← File content snapshots
 │       ├── <hash_1>
 │       ├── <hash_2>
 │       └── ...
 ├── staging/              ← Temporary file storage before commit
 ├── HEAD.txt              ← Current commit ID (pointer)
 ├── index.txt             ← Staging index: filename→hash mapping
 └── config.txt            ← Repository metadata
```

### Data Flow

```
Working Directory
     ↓ (mygit add)
  Staging Area (.mygit/staging/)
        [index.txt tracks files]
     ↓ (mygit commit)
  Commit Snapshots (.mygit/objects/commits/)
        [stores metadata + file list]
  File Snapshots (.mygit/objects/files/)
        [stores actual file content]
     ↓ (mygit checkout / mygit log)
  History & Restoration
```

---

## 🛠️ Build Instructions

### Windows (g++ implementation)

```bash
# Navigate to project directory
cd MiniGit

# Build
.\build.bat

# Output: build/mygit.exe
```

### Manual Build
```bash
cd src
g++ -std=c++17 -Wall -Wextra -O2 \
    main.cpp CommandParser.cpp Repository.cpp StagingArea.cpp \
    Commit.cpp FileUtils.cpp DiffEngine.cpp \
    -o ../build/mygit.exe
```

---

## 📋 Usage Examples

### Basic Workflow
```bash
# Initialize a project
mygit init

# Create/modify files
echo "Hello" > readme.txt
echo "World" > main.cpp

# Stage files
mygit add readme.txt
mygit add main.cpp

# Check status
mygit status

# Commit
mygit commit "Initial commit: add readme and main"

# View history
mygit log

# View changes
mygit diff readme.txt

# Create another commit
echo "More content" >> readme.txt
mygit add readme.txt
mygit commit "Update readme"

# Go back to first commit
mygit checkout <first-commit-id>

# Return to latest
mygit checkout <latest-commit-id>
```

---

## 🌟 Key Design Decisions

| Decision | Why |
|----------|-----|
| Separate staging area from commits | Clear "three states": working → staged → committed |
| Store file content snapshots | Enable diff and checkout without re-reading original files |
| Hash-based file tracking | Simple change detection before commit |
| Parent commit references | Enable history chain walking backward |
| Linux/Windows compatible paths | Use `std::filesystem` for cross-platform support |
| Minimal external deps | Only C++17 standard library |

---

## 🧪 Testing & Verified Scenarios

All 7 commands tested with:
- ✅ Single file commits
- ✅ Multiple file commits
- ✅ Commit history traversal
- ✅ File status tracking across history
- ✅ File modifications and diffing
- ✅ Checkout to previous commits
- ✅ Check out to latest commits

---

## 📁 Project Structure

```
MiniGit/
 ├── src/
 │   ├── main.cpp
 │   ├── CommandParser.h/.cpp
 │   ├── Repository.h/.cpp
 │   ├── StagingArea.h/.cpp
 │   ├── Commit.h/.cpp
 │   ├── FileUtils.h/.cpp
 │   ├── DiffEngine.h/.cpp
 │   └── Common.h
 ├── build/
 │   └── mygit.exe
 ├── build.bat
 └── README.md (this file)
```

---

## 🎓 Educational Value

This project teaches:
- **File I/O** - Reading/writing files, recursive directory traversal
- **Hashing** - Simple hash functions for change detection
- **Object-oriented design** - Modular classes with clear responsibilities
- **CLI design** - Argument parsing, user error handling
- **Data structures** - Maps for indexing, vectors for collections
- **Version control concepts** - Commits, staging, history
- **Cross-platform development** - Using `std::filesystem`
- **Professional C++ practices** - const correctness, exception handling, modular code

---

## 🔧 Implementation Notes

### Simplifications vs. Real Git
1. **Commits only track added/modified files, not full tree** (acceptable for scope)
2. **Simple deterministic custom hash instead of cryptographic hashing
3. **No branch support** (always "main")
4. **No merging** (linear history only)
5. **No compression** (files stored as-is)
6. **No garbage collection** (old objects never deleted)

### Known Limitations
- File permissions not preserved
- No support for binary files (encoding assumptions)
- No conflict resolution
- No remote operations
- Limited to single branch ("main")

---

## 🚀 Possible Extensions

After the core 7 features work, you could add:
1. **Branches** - Create/switch/merge branches
2. **Tags** - Name specific commits
3. **Ignore files** - `.mygitignore` support
4. **Better diff** - Implement Levenshtein distance or Myers' algorithm
5. **Compression** - Compress stored file content
6. **Network** - Push/pull between repositories
7. **Staging deletion** - Remove files from staging
8. **Blame** - Show who changed each line
9. **Stash** - Save uncommitted changes temporarily
10. **Config** - User name/email settings

---

## 💡 Code Quality Highlights

- ✅ Modular .h/.cpp separation
- ✅ Meaningful class and function names
- ✅ Const correctness
- ✅ Exception handling
- ✅ Clear responsibility division
- ✅ Windows path compatibility
- ✅ No global variables
- ✅ Comprehensive comments where needed
- ✅ Proper file system error handling

---

## 📚 C++ Concepts Used

- `std::filesystem` for cross-platform file operations
- `std::string`, `std::vector`, `std::map` for data structures
- `std::stringstream` for string building
- `std::unique_ptr` for memory management
- Exception handling (`try`/`catch`)
- Pass-by-reference for efficiency
- Const correctness
- Static methods for utility functions
- File I/O with proper resource management

---

## 📄 License

Educational purposes — feel free to use and modify for learning.

---

## 👨‍💻 Author Notes

This project successfully demonstrates:
- Intermediate-to-advanced C++ systems programming
- Clear architecture and design patterns  
- Complete end-to-end feature implementation
- Testing and debugging practices
- Cross-platform code writing
- Clean, maintainable code

**Status: Feature-complete and stable for educational use** ✅

All 7 core features fully implemented and tested.
