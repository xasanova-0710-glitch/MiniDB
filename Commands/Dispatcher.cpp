#include "Dispatcher.hpp"

#include "CreateTable.hpp"
#include "Delete.hpp"
#include "Describe.hpp"
#include "DropTable.hpp"
#include "Help.hpp"
#include "Insert.hpp"
#include "Load.hpp"
#include "Parser.hpp"
#include "Save.hpp"
#include "Select.hpp"
#include "Tables.hpp"
#include "Update.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace commands {

bool dispatch(Database& db, const std::string& line) {
    const auto tokens = tokenize(line);
    if (tokens.empty()) {
        return true;
    }

    const std::string command = upper(tokens[0]);

    if (command == "EXIT" || command == "QUIT") {
        return false;
    }

    if (command == "CREATE" &&
        tokens.size() >= 2 && upper(tokens[1]) == "TABLE") {
        createTable(db, line, tokens);
    }
    else if (command == "DROP" &&
             tokens.size() >= 2 && upper(tokens[1]) == "TABLE") {
        dropTable(db, tokens);
    }
    else if (command == "INSERT" &&
             tokens.size() >= 2 && upper(tokens[1]) == "INTO") {
        insertInto(db, line, tokens);
    }
    else if (command == "SELECT") {
        selectRows(db, tokens);
    }
    else if (command == "UPDATE") {
        updateRows(db, tokens);
    }
    else if (command == "DELETE") {
        deleteRows(db, tokens);
    }
    else if (command == "TABLES") {
        listTables(db, tokens);
    }
    else if (command == "DESCRIBE") {
        describeTable(db, tokens);
    }
    else if (command == "SAVE") {
        saveDatabase(db, tokens);
    }
    else if (command == "LOAD") {
        loadDatabase(db, tokens);
    }
    else if (command == "HELP") {
        printHelp(tokens);
    }
    else {
        std::cout << "Unknown command. Type HELP.\n";
    }

    return true;
}

}