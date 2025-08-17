# GitLite – Lightweight Version Control System

**Duration:** Oct 2024 – Dec 2024  
**Type:** Self Project  

## 1. Introduction
GitLite is a custom-built, lightweight version control system (VCS) implemented in C++, inspired by Git’s core architecture and functionality. It allows developers to efficiently track file changes, manage multiple branches, and revert to previous states. The system provides essential version control commands like `add`, `commit`, `branch`, `checkout`, `revert`, and `diff`, while ensuring storage efficiency through compression and data integrity via cryptographic hashing.

## 2. Objectives
- Provide a minimal but functional VCS for learning and experimentation.
- Implement branch-based version tracking and file change detection.
- Ensure storage efficiency via compression.
- Maintain data integrity with secure hashing.

## 3. Key Features

### 3.1 Core VCS Commands
- `add <file>` – Stages files for commit.
- `commit -m "<message>"` – Creates a new snapshot of the staged files.
- `revert <commit_id>` – Restores files to a previous commit.
- `branch <branch_name>` – Creates a new branch.
- `checkout <branch|commit>` – Switches to another branch or commit state.
- `diff` – Shows line-by-line differences using an LCS (Longest Common Subsequence) algorithm.

### 3.2 Multi-Branch Management
- Each branch maintains its own commit history.
- Supports switching between branches without losing uncommitted changes.

### 3.3 Data Integrity & Storage Optimization
**SHA-1 Hashing:**
- Ensures unique identification of commits and objects.
- Detects accidental or malicious file alterations.

**Zlib Compression:**
- Reduces disk usage by compressing file objects.

**Content-Addressable Storage:**
- Objects stored by hash to avoid duplication.

### 3.4 Diff & Change Detection
- LCS-based diff algorithm ensures precise line-by-line difference detection.
- Minimizes commit size by storing only changed content (delta storage).

## 4. System Architecture

### 4.1 Components
- **Workspace:** Directory containing user files under version control.
- **Staging Area:** Temporary storage where added files await commit.
- **Object Store (`.gitlite/objects`):**
  - Blob Objects – File contents (compressed & hashed)
  - Tree Objects – Directory structure and blob references
  - Commit Objects – Metadata (author, timestamp, parent commit)
- **Branch & Head Management:**
  - `refs/heads/` – Stores pointers to branch tips
  - `HEAD` – Points to the current branch or commit

## 5. Workflow
1. **Initialization:** `gitlite init` creates repository structure.
2. **Adding Files:** `gitlite add <file>` stages files with SHA-1 hashing and zlib compression.
3. **Committing Changes:** Creates commit object linking blobs and trees.
4. **Branching:** Creates independent development lines.
5. **Checkout:** Switches workspace to match target commit or branch.
6. **Diff & Revert:** Compare files and restore to any commit.

## 6. Implementation Details
- **Language:** C++
- **Libraries:**
  - OpenSSL (libcrypto) – SHA-1 hashing
  - zlib – File compression/decompression
- **Algorithms:**
  - SHA-1 Hashing – Unique object identification
  - LCS (Longest Common Subsequence) – Diff computation
- **Compile Command:**
```bash
g++ -o gitlite main.cpp repo.cpp objects.cpp diff.cpp -lcrypto -lz
./gitlite
```

## 7. Advantages & Highlights
- **Compact & Fast:** Minimal implementation with core Git-like features.
- **Accurate Diffing:** LCS ensures precise change detection.
- **Efficient Storage:** Compression and content-addressable storage avoid redundancy.
- **Educational Value:** Offers deep understanding of Git internals.

## 8. Future Enhancements
- Merge & Conflict Resolution: Support for merging branches.
- Remote Sync: Push/pull functionality over network.
- Stashing: Temporary save of uncommitted changes.
- User Authentication: For secure remote operations.

## 9. Tech Stack
- **Language:** C++
- **Libraries:** OpenSSL (SHA-1), zlib (compression)
- **Algorithms:** LCS for diffing, SHA-1 for integrity
