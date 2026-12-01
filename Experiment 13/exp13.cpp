
#include <iostream>
#include <vector>

import pipeline;

using namespace std;

int main()
{
    vector<int> data = {-8, 12, 25, 7, 40, 10, 18};

    vector<int> result = processData(data);

    cout << "Original Data: ";

    for (int value : data)
    {
        cout << value << " ";
    }

    cout << "\nProcessed Data: ";

    for (int value : result)
    {
        cout << value << " ";
    }

    cout << endl;

    return 0;
}
