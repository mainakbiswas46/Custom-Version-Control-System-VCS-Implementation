#include "common.h"

// Command declarations
int cmd_init();
int cmd_add(const string& filename);
int cmd_commit(const string& message);
int cmd_log();
int cmd_status();
int cmd_revert(const string& commitHash);  // CHANGED: checkout -> revert
int cmd_diff();
int cmd_help();

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cmd_help();
        return 1;
    }
    
    string command = argv[1];
    
    if (command == "init") {
        return cmd_init();
    } else if (command == "add") {
        if (argc < 3) {
            cout << "usage: gitlite add <file>\n";
            return 1;
        }
        return cmd_add(argv[2]);
    } else if (command == "commit") {
        if (argc < 3) {
            cout << "usage: gitlite commit <message>\n";
            return 1;
        }
        return cmd_commit(argv[2]);
    } else if (command == "log") {
        return cmd_log();
    } else if (command == "status") {
        return cmd_status();
    } else if (command == "revert") {  // CHANGED: checkout -> revert
        if (argc < 3) {
            cout << "usage: gitlite revert <commit-hash>\n";  // CHANGED: checkout -> revert
            return 1;
        }
        return cmd_revert(argv[2]);  // CHANGED: checkout -> revert
    } else if (command == "diff") {
        return cmd_diff();
    } else if (command == "help" || command == "--help") {
        return cmd_help();
    } else {
        cout << "gitlite: '" << command << "' is not a gitlite command. See 'gitlite help'.\n";
        return 1;
    }
}
