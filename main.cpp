#include <iostream>
#include "Library.h"

using namespace std;

int main() {
    Library lib("/home/zain/Documents/smart_library");

    lib.insertBook(101, "Ai_asm0", "/media/zain/E898406F98403DF6/3. AI/Ai_asm0.pdf");
    lib.insertBook(205, "Ai_asm1", "/media/zain/E898406F98403DF6/3. AI/Ai_asm1.pdf");
    lib.insertBook(300, "Ai_Lab1", "/media/zain/E898406F98403DF6/3. AI/Ai_Lab1.pdf");

    if (lib.searchBook(205)) {
        cout << "Book 205 found\n";
    } else {
        cout << "Book 205 not found\n";
    }

    lib.displayBook(101);

    cout << "\n--- All Books in Library ---\n";
    lib.displayBooks();

    cout << "\nSmallest ID: " << lib.getSmallestBookID() << "\n";
    cout << "Largest ID: " << lib.getLargestBookID() << "\n";

    cout << "\nOpening book with ID 101...\n";
    lib.openBook(101);

    return 0;
}
