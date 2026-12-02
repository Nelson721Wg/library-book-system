#include "Book.h"
int main() {
    Book b;
    // Incorrect data types: numbers passed where text (string) is expected
    b.setBookDetails(1984, 12345, 9780451524935, true, 20240305);
    return 0;
}
