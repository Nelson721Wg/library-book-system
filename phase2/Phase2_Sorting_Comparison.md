# ICT0008 Assessment 2 - Task 3: Phase 2 Design Notes

Student: Nelson Santoso Wang (16445)

## Phase 2 class design
See `Phase2_Class_Diagram.png`.

- `Book` is the base class. It holds the shared attributes (title, author, ISBN, availability, dateAdd) and the borrowing, returning and sorting methods. The attributes are protected so child classes can use them.
- `HardcopyBook` inherits from `Book` and adds a shelf number.
- `EBook` inherits from `Book` and adds an end-of-license date and a method that checks whether the license has expired.
- `displayBookDetails()` is virtual and is overridden in both child classes. The base class has a virtual destructor.

## Sorting techniques compared

| Criteria | Bubble sort | Insertion sort | Merge sort | Quick sort |
|---|---|---|---|---|
| Best case time | O(n) with early exit | O(n) | O(n log n) | O(n log n) |
| Average time | O(n^2) | O(n^2) | O(n log n) | O(n log n) |
| Worst case time | O(n^2) | O(n^2) | O(n log n) | O(n^2) |
| Extra memory | O(1) | O(1) | O(n) | O(log n) stack |
| Stable | Yes | Yes | Yes | No |
| Best suited for | Teaching only | Small or nearly sorted data | Large data, stable order needed | Large random data |

## Recommendation
For the current small collection, and for adding a few new books to a list that is already sorted, keep insertion sort. Once the library grows and holds hardcopy books and e-books together in one collection, use merge sort, because its running time is predictable and it is stable. The comparator should compare the ISBN returned by `getISBN()`, so the same sorting code works for both `HardcopyBook` and `EBook` objects stored as `Book` pointers.

## References
Cormen, T.H., Leiserson, C.E., Rivest, R.L. and Stein, C. (2022) Introduction to Algorithms. 4th edn. Cambridge, MA: MIT Press.

Knuth, D.E. (1998) The Art of Computer Programming, Volume 3: Sorting and Searching. 2nd edn. Reading, MA: Addison-Wesley.
