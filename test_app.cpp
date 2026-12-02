// ICT0008 Assessment 3 - Test application for the Book class and sort function
#include "Book.h"
#include <iostream>
#include <string>
#include <cctype>

using namespace std;

// ---- helpers used only by the test application (to judge the data) ----
bool looksLikeValidISBN(const string& s) {
    if (s.size() != 13) return false;
    for (char c : s) if (!isdigit(static_cast<unsigned char>(c))) return false;
    return true;
}
bool looksLikeValidDate(const string& d) {            // expects YYYY-MM-DD
    if (d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit(static_cast<unsigned char>(d[i]))) return false;
    }
    int month = stoi(d.substr(5, 2));
    int day = stoi(d.substr(8, 2));
    return month >= 1 && month <= 12 && day >= 1 && day <= 31;
}
bool isSortedAscending(Book b[], int n) {
    for (int i = 1; i < n; i++)
        if (b[i - 1].getISBN() > b[i].getISBN()) return false;
    return true;
}
void header() {
    cout << "Title                           Author                ISBN            Status     Date Added" << endl;
    cout << string(95, '-') << endl;
}
void show(Book b[], int n) {
    header();
    for (int i = 0; i < n; i++) b[i].displayBookDetails();
}

int main() {
    // ===== Step 2a: three books, CORRECT initialisation =====
    cout << "=== TEST 1: Three books with correct information ===" << endl;
    Book c1, c2, c3;
    c1.setBookDetails("To Kill a Mockingbird", "Harper Lee",  "9780061120084", false, "2024-01-20");
    c2.setBookDetails("Pride and Prejudice",   "Jane Austen", "9780141439518", true,  "2024-04-18");
    c3.setBookDetails("1984",                  "George Orwell","9780451524935", true,  "2024-03-05");
    Book correct[3] = {c1, c2, c3};
    show(correct, 3);
    for (int i = 0; i < 3; i++)
        cout << "Book " << i + 1 << ": ISBN valid = " << (looksLikeValidISBN(correct[i].getISBN()) ? "yes" : "NO")
             << " -> " << (looksLikeValidISBN(correct[i].getISBN()) ? "PASS" : "FAIL") << endl;

    // ===== Step 2b: three books, INCORRECT initialisation =====
    cout << endl << "=== TEST 2: Three books with incorrect information ===" << endl;
    Book w1, w2, w3;
    w1.setBookDetails("", "", "", true, "");                                     // empty data
    w2.setBookDetails("Wrong Data", "123456", "ABC-XYZ-9", true, "2024-99-99");  // letters in ISBN, impossible date
    w3.setBookDetails("Short ISBN Book", "Test Author", "12345", false, "13/11/2026"); // ISBN too short, wrong date format
    Book wrong[3] = {w1, w2, w3};
    show(wrong, 3);
    cout << "Checking what the class did with the bad data:" << endl;
    string isbns[3] = {w1.getISBN(), w2.getISBN(), w3.getISBN()};
    string dates[3] = {"", "2024-99-99", "13/11/2026"};   // the dateAdd values given above
    for (int i = 0; i < 3; i++)
        cout << "Incorrect book " << i + 1
             << ": ISBN valid = " << (looksLikeValidISBN(isbns[i]) ? "yes" : "NO")
             << " | date valid = " << (looksLikeValidDate(dates[i]) ? "yes" : "NO")
             << " | rejected by class = NO" << endl;
    cout << "Result: FAIL - the class accepted all incorrect data without any error." << endl;

    // ===== Step 3: three arrays of three books, different order =====
    Book A[3], D[3], M[3];
    // 3a ascending order added
    A[0].setBookDetails("To Kill a Mockingbird", "Harper Lee",   "9780061120084", false, "2024-01-20");
    A[1].setBookDetails("Pride and Prejudice",   "Jane Austen",  "9780141439518", true,  "2024-04-18");
    A[2].setBookDetails("1984",                  "George Orwell","9780451524935", true,  "2024-03-05");
    // 3b descending order added
    D[0].setBookDetails("1984",                  "George Orwell","9780451524935", true,  "2024-03-05");
    D[1].setBookDetails("Pride and Prejudice",   "Jane Austen",  "9780141439518", true,  "2024-04-18");
    D[2].setBookDetails("To Kill a Mockingbird", "Harper Lee",   "9780061120084", false, "2024-01-20");
    // 3c mixed order added
    M[0].setBookDetails("Pride and Prejudice",   "Jane Austen",  "9780141439518", true,  "2024-04-18");
    M[1].setBookDetails("1984",                  "George Orwell","9780451524935", true,  "2024-03-05");
    M[2].setBookDetails("To Kill a Mockingbird", "Harper Lee",   "9780061120084", false, "2024-01-20");

    // ===== Step 4: call sort on all three arrays =====
    Book* arrays[3] = {A, D, M};
    const char* names[3] = {"Array A (ascending order added)", "Array B (descending order added)", "Array C (mixed order added)"};
    for (int k = 0; k < 3; k++) {
        cout << endl << "=== TEST " << 3 + k << ": " << names[k] << " ===" << endl;
        cout << "Before sort:" << endl;  show(arrays[k], 3);
        Book::sortBookData(arrays[k], 3);
        cout << "After sort:" << endl;   show(arrays[k], 3);
        cout << "Sorted by ISBN ascending: " << (isSortedAscending(arrays[k], 3) ? "PASS" : "FAIL") << endl;
    }
    return 0;
}
