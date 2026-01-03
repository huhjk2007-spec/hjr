#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <vector>

using namespace std;

// Define the mapping of item types and subtypes to their corresponding values
map<pair<string, string>, int> itemTypeMapping = {
    {{"ITEM_SKILLBOOK", "UNKNOWN"}, 13}, // Example mapping for ITEM_MATERIAL with SubType UNK23_2
    {{"ITEM_METIN", "UNKNOWN"}, 13}, // Example mapping for ITEM_MATERIAL with SubType UNK23_1
    {{"ITEM_RESOURCE", "UNKNOWN"}, 14 }, // Example mapping for ITEM_RESOURCE with SubType UNKNOWN
    {{"ITEM_MATERIAL", "UNKNOWN"}, 14},           // Mapping for ITEM_METIN with SubType UNKNOWN
    {{"ITEM_GIFTBOX", "UNKNOWN"}, 12},           // Mapping for ITEM_METIN with SubType UNKNOWN
    {{"ITEM_GACHA", "UNKNOWN"}, 12},           // Mapping for ITEM_METIN with SubType UNKNOWN
    {{"ITEM_USE", "USE_CHANGE_ATTRIBUTE"}, 15},           // Mapping for ITEM_METIN with SubType UNKNOWN
    {{"ITEM_USE", "USE_CHANGE_ATTRIBUTE2"}, 15},           // Mapping for ITEM_METIN with SubType UNKNOWN
    {{"ITEM_USE", "USE_CHANGE_COSTUME_ATTR"}, 15},           // Mapping for ITEM_METIN with SubType UNKNOWN
};

// Function to process a line and update the last value
string processLine(const string& line) {
    string modifiedLine = line;
    istringstream iss(line);
    string token;
    vector<string> tokens;

    // Split the line by tabs and store tokens in a vector
    while (getline(iss, token, '\t')) {
        tokens.push_back(token);
    }

    if (tokens.size() >= 4) {
        string itemType = tokens[2];
        string subType = tokens[3];
        pair<string, string> itemTypeSubType = make_pair(itemType, subType);

        // Check if a mapping exists for both item type and subtype
        if (itemTypeMapping.find(itemTypeSubType) != itemTypeMapping.end()) {
            // Update the last token with the mapped value
            tokens.back() = to_string(itemTypeMapping[itemTypeSubType]);
        }
        else {
            // Check if a mapping exists for item type without considering subtype
            pair<string, string> itemTypeUnknown = make_pair(itemType, "UNKNOWN");
            if (itemTypeMapping.find(itemTypeUnknown) != itemTypeMapping.end()) {
                // Update the last token with the mapped value for item type only
                tokens.back() = to_string(itemTypeMapping[itemTypeUnknown]);
            }
        }

        // Recreate the modified line
        modifiedLine = tokens[0];
        for (size_t i = 1; i < tokens.size(); ++i) {
            modifiedLine += '\t' + tokens[i];
        }
    }

    return modifiedLine;
}

int main() {
    string inputFilePath = "item_proto.txt"; // Replace with the actual file path
    string outputFilePath = "item_proto_new.txt"; // Replace with the desired output file path

    ifstream inputFile(inputFilePath);
    ofstream outputFile(outputFilePath);

    if (!inputFile) {
        cerr << "Error opening input file." << endl;
        return 1;
    }

    if (!outputFile) {
        cerr << "Error opening output file." << endl;
        return 1;
    }

    string line;
    while (getline(inputFile, line)) {
        string modifiedLine = processLine(line);
        outputFile << modifiedLine << endl;
    }

    inputFile.close();
    outputFile.close();

    cout << "File processing complete. Modified data saved to " << outputFilePath << endl;

    return 0;
}
