#include "common.h"

bool isVCSInitialized() {
    return fs::exists(".gitlite");
}

string generateHash(const string& content) {
    hash<string> hasher;
    size_t hashValue = hasher(content + to_string(time(nullptr)));
    stringstream ss;
    ss << hex << hashValue;
    return ss.str().substr(0, 7);
}

string getCurrentTimestamp() {
    auto t = time(nullptr);
    auto tm = *localtime(&t);
    stringstream ss;
    ss << put_time(&tm, "%a %b %d %H:%M:%S %Y");
    return ss.str();
}

string getCurrentAuthor() {
    return "Developer <dev@example.com>";
}

vector<string> getStagedFiles() {
    if (!fs::exists(".gitlite/index")) return {};
    
    vector<string> files;
    ifstream file(".gitlite/index");
    string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            files.push_back(line);
        }
    }
    return files;
}

void saveStagedFiles(const vector<string>& files) {
    ofstream file(".gitlite/index");
    for (const string& filename : files) {
        file << filename << "\n";
    }
}

vector<Commit> loadCommits() {
    vector<Commit> commits;
    if (!fs::exists(".gitlite/logs/commits")) return commits;
    
    ifstream file(".gitlite/logs/commits");
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        istringstream iss(line);
        Commit commit;
        string isSnapshotStr;
        iss >> commit.id >> commit.hash >> isSnapshotStr;
        commit.isSnapshot = (isSnapshotStr == "1");
        
        // Load full commit details from object
        Commit fullCommit = loadCommitFromHash(commit.hash);
        fullCommit.id = commit.id;
        fullCommit.isSnapshot = commit.isSnapshot;
        commits.push_back(fullCommit);
    }
    return commits;
}

Commit loadCommitFromHash(const string& hash) {
    Commit commit;
    
    // Git-style object storage: .gitlite/objects/ab/cdef...
    string objectDir = ".gitlite/objects/" + hash.substr(0, 2);
    string objectFile = objectDir + "/" + hash.substr(2);
    
    if (!fs::exists(objectFile)) {
        return commit; // Return empty commit if not found
    }
    
    ifstream file(objectFile);
    string line;
    
    // Read commit object format
    getline(file, commit.hash);
    getline(file, commit.message);
    getline(file, commit.author);
    getline(file, commit.timestamp);
    
    // Read files
    string fileCount;
    getline(file, fileCount);
    int count = stoi(fileCount);
    
    for (int i = 0; i < count; i++) {
        string filename;
        getline(file, filename);
        commit.files.push_back(filename);
    }
    
    // Read operations
    string opCount;
    getline(file, opCount);
    int oCount = stoi(opCount);
    
    for (int i = 0; i < oCount; i++) {
        string operation;
        getline(file, operation);
        commit.operations.push_back(operation);
    }
    
    return commit;
}

void saveCommit(const Commit& commit) {
    // Save commit object in Git-style directory structure
    string objectDir = ".gitlite/objects/" + commit.hash.substr(0, 2);
    fs::create_directories(objectDir);
    
    string objectFile = objectDir + "/" + commit.hash.substr(2);
    ofstream file(objectFile);
    
    // Write commit object
    file << commit.hash << "\n";
    file << commit.message << "\n";
    file << commit.author << "\n";
    file << commit.timestamp << "\n";
    file << commit.files.size() << "\n";
    for (const string& filename : commit.files) {
        file << filename << "\n";
    }
    file << commit.operations.size() << "\n";
    for (const string& operation : commit.operations) {
        file << operation << "\n";
    }
    
    // Update logs with minimal info (just ID, hash, snapshot flag)
    ofstream logFile(".gitlite/logs/commits", ios::app);
    logFile << commit.id << " " << commit.hash << " " << (commit.isSnapshot ? "1" : "0") << "\n";
    
    // Update HEAD
    ofstream headFile(".gitlite/HEAD");
    headFile << commit.hash;
    
    // Update refs/heads/master
    ofstream masterRef(".gitlite/refs/heads/master");
    masterRef << commit.hash;
}

void createSnapshot(int commitId, const vector<string>& files) {
    string snapshotDir = ".gitlite/snapshots/" + to_string(commitId);
    fs::create_directories(snapshotDir);
    
    // Copy current files to snapshot
    for (const string& filename : files) {
        if (fs::exists(filename)) {
            string destPath = snapshotDir + "/" + filename;
            fs::create_directories(fs::path(destPath).parent_path());
            fs::copy_file(filename, destPath, fs::copy_options::overwrite_existing);
        }
    }
}

void removePrevFolder() {
    if (fs::exists(".gitlite/prev")) {
        fs::remove_all(".gitlite/prev");
    }
}

void createPrevSnapshot(const vector<string>& files) {
    // Remove existing prev folder
    removePrevFolder();
    
    // Create prev folder inside .gitlite
    fs::create_directory(".gitlite/prev");
    
    for (const string& filename : files) {
        if (fs::exists(filename)) {
            string destPath = ".gitlite/prev/" + filename;
            fs::create_directories(fs::path(destPath).parent_path());
            fs::copy_file(filename, destPath, fs::copy_options::overwrite_existing);
        }
    }
}

vector<string> readFileLines(const string& filepath) {
    vector<string> lines;
    ifstream file(filepath);
    string line;
    while (getline(file, line)) {
        lines.push_back(line);
    }
    return lines;
}

vector<string> getModifiedFiles() {
    vector<string> modified;
    if (!fs::exists(".gitlite/tracked")) return modified;
    
    ifstream file(".gitlite/tracked");
    string filename;
    while (getline(file, filename)) {
        if (fs::exists(filename)) {
            modified.push_back(filename);
        }
    }
    return modified;
}

vector<string> getUntrackedFiles() {
    vector<string> untracked;
    
    for (const auto& entry : fs::directory_iterator(".")) {
        if (entry.is_regular_file()) {
            string filename = entry.path().filename().string();
            if (filename[0] != '.' && filename != "gitlite" && !isFileTracked(filename)) {
                untracked.push_back(filename);
            }
        }
    }
    return untracked;
}

bool isFileTracked(const string& filename) {
    if (!fs::exists(".gitlite/tracked")) return false;
    
    ifstream file(".gitlite/tracked");
    string line;
    while (getline(file, line)) {
        if (line == filename) return true;
    }
    return false;
}

void trackFile(const string& filename) {
    ofstream file(".gitlite/tracked", ios::app);
    file << filename << "\n";
}

// Your LCS implementation
vector<vector<int>> LCS(const vector<string>& prev, const vector<string>& curr) {
    int n = prev.size(), m = curr.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (prev[i - 1] == curr[j - 1])
                dp[i][j] = dp[i - 1][j - 1] + 1; // match → extend LCS
            else
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]); // take best from top or left
        }
    }
    return dp;
}

// Your diff implementation with + and - notation
void diff(const vector<string>& prev, const vector<string>& curr,
          const vector<vector<int>>& dp, int i, int j,
          vector<string>& ops) {
    if (i == 0 && j == 0) return;
    
    // No Changes : Same Lines -> go Diagonally Up-Left
    if (i > 0 && j > 0 && prev[i - 1] == curr[j - 1]) {
        diff(prev, curr, dp, i - 1, j - 1, ops);
    }
    // ADD : Line in Curr not in Prev -> Insert at Index
    else if (j > 0 && (i == 0 || dp[i][j - 1] >= dp[i - 1][j])) {
        diff(prev, curr, dp, i, j - 1, ops);
        ops.push_back("+ " + to_string(j - 1) + " " + curr[j - 1]);
    }
    // REM : Line in Prev not in Curr -> Remove from Index
    else if (i > 0) {
        diff(prev, curr, dp, i - 1, j, ops);
        ops.push_back("- " + to_string(i - 1) + " " + prev[i - 1]);
    }
}



int findNearestSnapshot(const vector<Commit>& commits, int targetCommitId) {
    int nearestSnapshot = 1; // Default to commit 1 (always a snapshot)
    
    for (const Commit& commit : commits) {
        if (commit.id <= targetCommitId && commit.isSnapshot) {
            nearestSnapshot = commit.id;
        } else if (commit.id > targetCommitId) {
            break;
        }
    }
    
    return nearestSnapshot;
}

void reconstructFilesFromCommit(const string& targetHash) {
    vector<Commit> commits = loadCommits();
    
    // Find target commit
    Commit targetCommit;
    bool found = false;
    for (const Commit& commit : commits) {
        if (commit.hash == targetHash) {
            targetCommit = commit;
            found = true;
            break;
        }
    }
    
    if (!found) {
        cout << "fatal: commit " << targetHash << " not found\n";
        return;
    }
    
    cout << "Checking out commit " << targetCommit.id << " (" << targetHash << ")\n";
    
    // Find nearest snapshot
    int snapshotId = findNearestSnapshot(commits, targetCommit.id);
    
    cout << "Using snapshot from commit " << snapshotId << " as base\n";
    
    // Step 1: Copy files from snapshot
    string snapshotDir = ".gitlite/snapshots/" + to_string(snapshotId);
    
    if (!fs::exists(snapshotDir)) {
        cout << "fatal: snapshot " << snapshotId << " not found\n";
        return;
    }
    
    // Get list of files from snapshot
    map<string, vector<string>> currentState;
    
    for (const auto& entry : fs::recursive_directory_iterator(snapshotDir)) {
        if (entry.is_regular_file()) {
            string relativePath = fs::relative(entry.path(), snapshotDir).string();
            currentState[relativePath] = readFileLines(entry.path().string());
        }
    }
    
    cout << "Loaded " << currentState.size() << " files from snapshot " << snapshotId << "\n";
    
    // Step 2: Apply operations from snapshot to target commit
    for (const Commit& commit : commits) {
        if (commit.id > snapshotId && commit.id <= targetCommit.id) {
            cout << "Applying operations from commit " << commit.id << " (" << commit.hash << ")\n";
            
            for (const string& operation : commit.operations) {
                size_t colonPos = operation.find(":");
                if (colonPos == string::npos) continue;
                
                string filename = operation.substr(0, colonPos);
                string op = operation.substr(colonPos + 1);
                
                // Ensure file exists in current state
                if (currentState.find(filename) == currentState.end()) {
                    currentState[filename] = vector<string>();
                }
                
                // Parse operation
                if (op.substr(0, 1) == "+") {
                    // ADD operation: + line_number content
                    size_t spacePos = op.find(" ", 2);
                    if (spacePos != string::npos) {
                        int lineNum = stoi(op.substr(2, spacePos - 2));
                        string content = op.substr(spacePos + 1);
                        
                        // Insert at specified line
                        if (lineNum <= currentState[filename].size()) {
                            currentState[filename].insert(currentState[filename].begin() + lineNum, content);
                        } else {
                            currentState[filename].push_back(content);
                        }
                    }
                } else if (op.substr(0, 1) == "-") {
                    // REM operation: - line_number content
                    size_t spacePos = op.find(" ", 2);
                    if (spacePos != string::npos) {
                        int lineNum = stoi(op.substr(2, spacePos - 2));
                        
                        // Remove at specified line
                        if (lineNum < currentState[filename].size()) {
                            currentState[filename].erase(currentState[filename].begin() + lineNum);
                        }
                    }
                }
            }
        }
    }
    
    // Step 3: Write reconstructed files to working directory
    cout << "Writing reconstructed files to working directory...\n";
    
    for (const auto& [filename, lines] : currentState) {
        // FIXED: Check if parent directory creation is needed
        fs::path filePath(filename);
        fs::path parentPath = filePath.parent_path();
        
        // Only create directories if parent path is not empty
        if (!parentPath.empty() && !fs::exists(parentPath)) {
            fs::create_directories(parentPath);
        }
        
        // Write file
        ofstream file(filename);
        for (const string& line : lines) {
            file << line << "\n";
        }
        
        cout << "  " << filename << " (" << lines.size() << " lines)\n";
    }
    
    // Step 4: Update HEAD to point to checked out commit
    ofstream headFile(".gitlite/HEAD");
    headFile << targetHash;
    
    cout << "HEAD is now at " << targetHash << "\n";
}
