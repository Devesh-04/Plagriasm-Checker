#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include <unordered_set>

using namespace std;

// Convert string to lowercase and remove punctuation
string cleanText(const string &text) {
    string result;
    for (char ch : text) {
        if (isalpha(ch) || isspace(ch)) {
            result += tolower(ch);
        }
    }
    return result;
}

// Split text into words
vector<string> splitWords(const string &text) {
    stringstream ss(text);
    string word;
    vector<string> words;
    while (ss >> word) {
        words.push_back(word);
    }
    return words;
}

// Build phrases of k words
vector<string> generatePhrases(const vector<string> &words, int k) {
    vector<string> phrases;
    for (size_t i = 0; i + k <= words.size(); ++i) {
        string phrase = words[i];
        for (int j = 1; j < k; ++j) {
            phrase += " " + words[i + j];
        }
        phrases.push_back(phrase);
    }
    return phrases;
}

// KMP LPS computation
vector<int> computeLPS(const string &pattern) {
    int n = pattern.size();
    vector<int> lps(n, 0);
    int len = 0;
    int i = 1;
    while (i < n) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i++] = len;
        } else {
            if (len != 0) len = lps[len - 1];
            else lps[i++] = 0;
        }
    }
    return lps;
}

// KMP search
bool KMPSearch(const string &text, const string &pattern) {
    int n = text.size(), m = pattern.size();
    vector<int> lps = computeLPS(pattern);
    int i = 0, j = 0;
    while (i < n) {
        if (text[i] == pattern[j]) {
            i++; j++;
        }
        if (j == m) return true; // Match found
        else if (i < n && text[i] != pattern[j]) {
            if (j != 0) j = lps[j - 1];
            else i++;
        }
    }
    return false;
}

// Read file content
string readFile(const string &filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "❌ Error: Could not open file " << filename << endl;
        exit(1);
    }
    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cout << "Usage: ./plagcheck file1.txt file2.txt\n";
        return 1;
    }

    // Step 1: Read and clean both files
    string text1 = readFile(argv[1]);
    string text2 = readFile(argv[2]);

    // Step 2: Tokenize into words
    vector<string> words1 = splitWords(text1);
    vector<string> words2 = splitWords(text2);

    // Step 3: Generate k-word phrases
    const int k = 5;
    vector<string> phrases1 = generatePhrases(words1, k);

    // Step 4: Check each phrase from file1 in file2 using KMP
    int matches = 0;
    unordered_set<string> matchedPhrases;
    for (const string &phrase : phrases1) {
        if (KMPSearch(text2, phrase)) {
            matches++;
            matchedPhrases.insert(phrase);
        }
    }

    // Step 5: Output results
    int total = phrases1.size();
    double similarity = (total == 0) ? 0.0 : (matches * 100.0 / total);

    cout << "✅ Matched phrases: " << matches << "\n";
    cout << "📄 Total phrases in " << argv[1] << ": " << total << "\n";
    cout << "📊 Similarity: " << similarity << "%\n";

    return 0;
}

