#include <iostream>
#include <fstream>
#include <string>
#include "minisched.hpp"

using namespace std;

int main()
{
    ofstream fifo(FIFO_PATH);

    if (!fifo.is_open())
    {
        cerr << "Unable to open FIFO!" << endl;
        return 1;
    }

    string job;

    cout << "Enter job command (example: RUN 5): ";
    getline(cin, job);

    fifo << job << endl;

    fifo.close();

    cout << "Job submitted successfully!" << endl;

    return 0;
}
