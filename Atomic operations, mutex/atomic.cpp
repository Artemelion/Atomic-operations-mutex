#include <iostream>
#include <fstream>
#include <thread>
#include <mutex>
#include <atomic>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

// TASK 0
const int ARRAY_SIZE = 100;
int globalArray[ARRAY_SIZE];

atomic<int> counter = 0;

void FillArrayRandom()
{
    srand(time(0));
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        globalArray[i] = rand() % 41 - 20;
    }
}

void CountEven()
{
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        if (globalArray[i] % 2 == 0) { counter++; }
    }
}

void CountNegative()
{
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        if (globalArray[i] < 0) { counter++; }
    }
}


// TASK 1
mutex fileMutex;
string logFile = "Log.txt";

void ClearLogFile()
{
    ofstream clearFile(logFile, ios::trunc); 
    clearFile.close();
}

void WriteLog(int linesInThread)
{
    fileMutex.lock();

    ofstream file(logFile, ios::app);
    if (file.is_open())
    {
        for (int i = 1; i <= linesInThread; i++)
        {
            file << "Log line\n";
        }

    }

    fileMutex.unlock();
}

void ReadPrintLog()
{
    ifstream file(logFile);
    string line;
    while (getline(file, line))
        cout << line << endl;
}

int main()
{
    // TASK 0
    FillArrayRandom();

    counter = 0;
    thread evenThread(CountEven);
    evenThread.join();
    cout << "Even elements count: " << counter << endl;

    counter = 0;
    thread negativeThread(CountNegative);
    negativeThread.join();
    cout << "Negative elements count: " << counter << endl;

    // TASK 1
    ClearLogFile();

    const int LINES_IN_THREAD = 7;

    thread t1(WriteLog, LINES_IN_THREAD);
    thread t2(WriteLog, LINES_IN_THREAD);
    thread t3(WriteLog, LINES_IN_THREAD);

    t1.join();
    t2.join();
    t3.join();

    cout << "\nLog\n";
    ReadPrintLog();

    cout << "\nEnd main thread\n";
    return 0;
}
