#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <filesystem>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <map>  

using namespace std;
namespace fs = filesystem;

struct Commit {
    int id;                    // Commit number (1, 2, 3...)
    string hash;              // SHA-like identifier
    string message;
    string author;
    string timestamp;
    vector<string> files;     // Files included in this commit
    vector<string> operations; // Diff operations (ADD/REM)
    bool isSnapshot;          // true for 1st and every 10th commit
};

// Core functions
bool isVCSInitialized();
string generateHash(const string& content);
string getCurrentTimestamp();
string getCurrentAuthor();

// Repository operations
vector<string> getStagedFiles();
void saveStagedFiles(const vector<string>& files);
vector<Commit> loadCommits();
void saveCommit(const Commit& commit);
Commit loadCommitFromHash(const string& hash);

// Snapshot operations - now inside .gitlite
void createSnapshot(int commitId, const vector<string>& files);
void removePrevFolder();
void createPrevSnapshot(const vector<string>& files);
vector<string> readFileLines(const string& filepath);

// File operations
vector<string> getModifiedFiles();
vector<string> getUntrackedFiles();
bool isFileTracked(const string& filename);
void trackFile(const string& filename);

// Diff operations - Your LCS implementation
vector<vector<int>> LCS(const vector<string>& prev, const vector<string>& curr);
void diff(const vector<string>& prev, const vector<string>& curr,
          const vector<vector<int>>& dp, int i, int j,
          vector<string>& ops);


// Add this to the existing function declarations in common.h
int findNearestSnapshot(const vector<Commit>& commits, int targetCommitId);
void reconstructFilesFromCommit(const string& targetHash);
#endif
