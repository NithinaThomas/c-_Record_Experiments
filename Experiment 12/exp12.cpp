
#include <iostream>
#include <fstream>
#include <cstring>
#include <memory>
#include <vector>
#include <iomanip>

using namespace std;

// Custom Allocator
template <typename T>
class CustomAllocator
{
public:
    using value_type = T;

    CustomAllocator() noexcept {}

    template <typename U>
    CustomAllocator(const CustomAllocator<U>&) noexcept {}

    T* allocate(size_t n)
    {
        cout << "Allocating memory for "
             << n << " object(s)\n";

        return static_cast<T*>(
            ::operator new(n * sizeof(T)));
    }

    void deallocate(T* p, size_t n) noexcept
    {
        cout << "Deallocating memory\n";
        ::operator delete(p);
    }
};

// File Record
struct FileRecord
{
    char fileName[50];
    int fileSize;
};

// Add file record
void addFile()
{
    FileRecord file{};

    cout << "Enter File Name: ";
    cin >> setw(50) >> file.fileName;

    cout << "Enter File Size (KB): ";
    cin >> file.fileSize;

    ofstream outFile(
        "filesystem.dat",
        ios::binary | ios::app);

    if (outFile)
    {
        outFile.write(
            reinterpret_cast<char*>(&file),
            sizeof(FileRecord));

        cout << "File record added successfully.\n";
    }
    else
    {
        cout << "Unable to open file.\n";
    }
}

// Display file records
void displayFiles()
{
    ifstream inFile("filesystem.dat", ios::binary);

    if (!inFile)
    {
        cout << "No file records found.\n";
        return;
    }

    inFile.seekg(0, ios::end);

    streamoff fileBytes =
        static_cast<streamoff>(inFile.tellg());

    if (fileBytes <= 0)
    {
        cout << "No file records found.\n";
        return;
    }

    if (fileBytes % sizeof(FileRecord) != 0)
    {
        cout << "Invalid or corrupted file records.\n";
        return;
    }

    size_t recordCount =
        fileBytes / sizeof(FileRecord);

    inFile.seekg(0, ios::beg);

    cout << "\n--- File System Records ---\n";

    // Using custom allocator with vector
    vector<FileRecord, CustomAllocator<FileRecord>> files;

    files.reserve(recordCount);

    long long totalSize = 0;

    for (size_t i = 0; i < recordCount; i++)
    {
        FileRecord file{};

        if (!inFile.read(
                reinterpret_cast<char*>(&file),
                sizeof(FileRecord)))
        {
            cout << "Error reading file records.\n";
            return;
        }

        files.push_back(file);
    }

    // Display all records
    for (const auto& file : files)
    {
        cout << "File Name : " << file.fileName << endl;

        cout << "File Size : "
             << file.fileSize << " KB" << endl;

        cout << "--------------------------\n";

        totalSize += file.fileSize;
    }

    // Display file statistics
    cout << "Total Files : " << files.size() << endl;

    cout << "Total Storage Used : "
         << totalSize << " KB" << endl;
}

int main()
{
    int choice;

    do
    {
        cout << "\nMINI FILE SYSTEM SIMULATOR\n";
        cout << "1. Add File\n";
        cout << "2. Display Files\n";
        cout << "3. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addFile();
            break;

        case 2:
            displayFiles();
            break;

        case 3:
            cout << "Exiting File System Simulator...\n";
            break;

        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 3);

    return 0;
}
