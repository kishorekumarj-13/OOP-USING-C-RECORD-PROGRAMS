
#include <iostream>
#include <fstream>
#include <cstring>
#include <memory>
using namespace std;

// Custom Allocator
template <typename T>
class TrackingAllocator {
public:
    using value_type = T;

    TrackingAllocator() {}

    template <typename U>
    TrackingAllocator(const TrackingAllocator<U>&) {}

    T* allocate(size_t n) {
        cout << "Reserving memory for " << n << " item(s)\n";
        return static_cast<T*>(::operator new(n * sizeof(T)));
    }

    void deallocate(T* p, size_t n) {
        cout << "Releasing memory\n";
        ::operator delete(p);
    }
};

// File Record
struct FileRecord {
    char fileName[50];
    int fileSize;
};

// Add File
void addFile() {
    FileRecord file = {};

    cout << "Enter File Name: ";
    cin.width(50);
    cin >> file.fileName;

    cout << "Enter File Size (KB): ";
    if (!(cin >> file.fileSize) || file.fileSize <= 0) {
        cout << "Invalid file size.\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    ofstream outFile("storage.dat", ios::binary | ios::app);

    if (outFile) {
        outFile.write((char*)&file, sizeof(file));
        cout << "File record added successfully.\n";
    }
    else {
        cout << "Unable to open storage file.\n";
    }

    outFile.close();
}

// Display Files
void displayFiles() {
    ifstream inFile("storage.dat", ios::binary);

    if (!inFile) {
        cout << "No file records found.\n";
        return;
    }

    FileRecord file;

    cout << "\n--- File System Records ---\n";

    while (inFile.read((char*)&file, sizeof(file))) {
        cout << "File Name : " << file.fileName << endl;
        cout << "File Size : " << file.fileSize << " KB\n";
        cout << "--------------------------\n";
    }

    inFile.close();
}

// Main Function
int main() {
    int choice;

    do {
        cout << "\nMINI FILE SYSTEM SIMULATOR\n";
        cout << "1. Add File\n";
        cout << "2. Display Files\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addFile();
                break;

            case 2:
                displayFiles();
                break;

            case 3:
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 3);

    return 0;
}
