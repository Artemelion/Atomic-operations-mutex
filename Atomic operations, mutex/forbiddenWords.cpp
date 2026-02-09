#include <iostream>
#include <fstream>
#include <string>

using namespace std;

char MakeLowerAscii(char ch)
{
    if (ch >= 'A' && ch <= 'Z')
        return ch + 32;
    return ch;
}

string MakeLowerString(const string& s)
{
    string out = s;
    for (int i = 0; i < (int)out.size(); i++)
        out[i] = MakeLowerAscii(out[i]);
    return out;
}

bool IsWordChar(char ch)
{
    if (ch >= '0' && ch <= '9') return true;
    if (ch >= 'A' && ch <= 'Z') return true;
    if (ch >= 'a' && ch <= 'z') return true;
    if (ch == '_') return true;
    return false;
}

bool IsWholeWord(const string& line, int pos, int len)
{
    bool leftOk = (pos == 0) || !IsWordChar(line[pos - 1]);
    bool rightOk = (pos + len >= (int)line.size()) || !IsWordChar(line[pos + len]);
    return leftOk && rightOk;
}

bool IsSeparator(char ch)
{
    if (ch == ' ' || ch == '\t') return true;
    if (ch == ',' || ch == '.' || ch == '!' || ch == '?' || ch == ';' || ch == ':') return true;
    if (ch == '(' || ch == ')' || ch == '"' || ch == '\'') return true;
    if (ch == '\r' || ch == '\n') return true;
    return false;
}

string MakeContextBySeparators(const string& line, int pos, int len)
{
    int left = pos;
    int right = pos + len - 1;

    while (left > 0 && !IsSeparator(line[left - 1]))
        left--;

    while (right + 1 < (int)line.size() && !IsSeparator(line[right + 1]))
        right++;

    string piece = line.substr(left, right - left + 1);
    int insidePos = pos - left;

    string out;
    out += piece.substr(0, insidePos);
    out += "[";
    out += piece.substr(insidePos, len);
    out += "]";
    out += piece.substr(insidePos + len);

    return out;
}

int main()
{
    string inputName = "input.txt";
    string forbiddenName = "forbidden.txt";
    string reportName = "report.txt";

    ifstream forbiddenFile(forbiddenName);
    if (!forbiddenFile.is_open())
        return 0;

    int wordsCount = 0;
    string tmp;

    while (getline(forbiddenFile, tmp))
        if (!tmp.empty())
            wordsCount++;

    forbiddenFile.close();
    if (wordsCount == 0)
        return 0;

    string* badWords = new string[wordsCount];
    string* badWordsLower = new string[wordsCount];

    forbiddenFile.open(forbiddenName);
    int idx = 0;
    while (getline(forbiddenFile, tmp))
    {
        if (tmp.empty())
            continue;
        badWords[idx] = tmp;
        badWordsLower[idx] = MakeLowerString(tmp);
        idx++;
    }
    forbiddenFile.close();

    ifstream inputFile(inputName);
    if (!inputFile.is_open())
        return 0;

    ofstream reportFile(reportName, ios::trunc);
    if (!reportFile.is_open())
        return 0;

    string line;
    int lineNumber = 0;
    int totalMatches = 0;

    while (getline(inputFile, line))
    {
        lineNumber++;
        string lowerLine = MakeLowerString(line);

        for (int w = 0; w < wordsCount; w++)
        {
            int startPos = 0;
            int wordLen = (int)badWordsLower[w].size();

            while (true)
            {
                int pos = (int)lowerLine.find(badWordsLower[w], startPos);
                if (pos == (int)string::npos)
                    break;

                if (IsWholeWord(line, pos, wordLen))
                {
                    totalMatches++;
                    reportFile << "Line: " << lineNumber
                        << " Pos: " << (pos + 1)
                        << " Word: " << badWords[w] << "\n";
                    reportFile << "Context: "
                        << MakeContextBySeparators(line, pos, wordLen) << "\n";
                    reportFile << "-----------------------------\n";
                }

                startPos = pos + 1;
            }
        }
    }

    reportFile << "TOTAL MATCHES: " << totalMatches << "\n";

    delete[] badWords;
    delete[] badWordsLower;

    return 0;
}
