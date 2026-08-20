#include <iostream>
#include <vector>
#include <list>
#include <algorithm>
#include <iterator>

using namespace std;


// ================================================================
// Helper function for printing a vector
// ================================================================

void printVector(const vector<int>& values)
{
    for (int value : values)
    {
        cout << value << " ";
    }

    cout << endl;
}


// ================================================================
// Exercise 10.9
// Own implementation of elimDups()
// ================================================================

void elimDups(vector<string>& words)
{
    // Sort the words so that equal words become adjacent.
    sort(words.begin(), words.end());

    cout << "After sort(): ";

    for (const string& word : words)
    {
        cout << word << " ";
    }

    cout << endl;


    // unique() moves unique elements to the beginning
    // and returns an iterator to the new logical end.
    auto uniqueEnd = unique(words.begin(), words.end());

    cout << "After unique(): ";

    // The vector still has its original size here.
    for (const string& word : words)
    {
        cout << word << " ";
    }

    cout << endl;


    // erase() actually removes the unused elements.
    words.erase(uniqueEnd, words.end());

    cout << "After erase(): ";

    for (const string& word : words)
    {
        cout << word << " ";
    }

    cout << endl;
}


int main()
{
    // ============================================================
    // 1. sort()
    // ============================================================

    cout << "=== sort() ===" << endl;

    vector<int> numbers = {
        50, 10, 40, 20, 30
    };

    cout << "Before sort(): ";
    printVector(numbers);

    // sort() rearranges the elements into ascending order.
    sort(numbers.begin(), numbers.end());

    cout << "After sort():  ";
    printVector(numbers);


    // ============================================================
    // 2. unique()
    // ============================================================

    cout << "\n=== unique() ===" << endl;

    vector<int> duplicates = {
        1, 1, 2, 2, 2, 3, 4, 4
    };

    cout << "Before unique(): ";
    printVector(duplicates);

    // unique() removes consecutive duplicates logically.
    // It does NOT change the vector size.
    auto uniqueEnd = unique(
        duplicates.begin(),
        duplicates.end()
    );

    cout << "After unique():  ";
    printVector(duplicates);

    // uniqueEnd points to the new logical end.
    cout << "Number of unique elements: "
        << distance(duplicates.begin(), uniqueEnd)
        << endl;


    // ============================================================
    // 3. erase() after unique()
    // ============================================================

    cout << "\n=== unique() + erase() ===" << endl;

    vector<int> values = {
        5, 5, 10, 10, 10, 20, 20, 30
    };

    cout << "Before: ";
    printVector(values);

    sort(values.begin(), values.end());

    auto newEnd = unique(
        values.begin(),
        values.end()
    );

    // unique() does not actually reduce the vector size.
    cout << "Size after unique(): "
        << values.size()
        << endl;

    // erase() actually removes the unused elements.
    values.erase(newEnd, values.end());

    cout << "After erase(): ";
    printVector(values);

    cout << "Final size: "
        << values.size()
        << endl;


    // ============================================================
    // 4. Exercise 10.6
    // Use fill_n() to set a sequence of integers to zero.
    // ============================================================

    cout << "\n=== Exercise 10.6 ===" << endl;

    vector<int> zeroValues(10);

    // The vector already contains 10 elements.
    // Therefore, writing 10 elements is safe.
    fill_n(
        zeroValues.begin(),
        10,
        0
    );

    cout << "After fill_n(): ";
    printVector(zeroValues);


    // ============================================================
    // 5. Exercise 10.7 (a)
    //
    // Original code:
    //
    // vector<int> vec;
    // list<int> lst;
    //
    // while (cin >> i)
    //     lst.push_back(i);
    //
    // copy(lst.cbegin(), lst.cend(), vec.begin());
    // 
    // Solution:
    // Use back_inserter(vec).
    // ============================================================

    cout << "\n=== Exercise 10.7 (a) ===" << endl;

    list<int> sourceList = {
        10, 20, 30, 40, 50
    };

    vector<int> destinationVector;

    // back_inserter() adds elements to the vector
    // using push_back().
    copy(
        sourceList.cbegin(),
        sourceList.cend(),
        back_inserter(destinationVector)
    );

    cout << "Copied values: ";
    printVector(destinationVector);


    // ============================================================
    // 6. Exercise 10.7 (b)
    //
    // Original code:
    //
    // vector<int> vec;
    // vec.reserve(10);
    // fill_n(vec.begin(), 10, 0);
    //
    // Problem:
    // reserve(10) increases capacity, but NOT size.
    //
    // The vector still contains zero elements.
    //
    // Solution 1:
    // resize(10)
    //
    // Solution 2:
    // Use back_inserter().
    // ============================================================

    cout << "\n=== Exercise 10.7 (b) ===" << endl;

    vector<int> reservedVector;

    // reserve() creates capacity for 10 elements,
    // but the vector still has size 0.
    reservedVector.reserve(10);

    cout << "Size after reserve(10): "
        << reservedVector.size()
        << endl;

    // Correct solution: resize the vector.
    reservedVector.resize(10);

    // Now 10 elements actually exist.
    fill_n(
        reservedVector.begin(),
        10,
        0
    );

    cout << "Size after resize(10): "
        << reservedVector.size()
        << endl;

    cout << "Vector: ";
    printVector(reservedVector);


    // ============================================================
    // 7. Exercise 10.8
    //
    // Why does back_inserter() not contradict the statement
    // that algorithms do not change container size?
    // ============================================================

    cout << "\n=== Exercise 10.8 ===" << endl;

    vector<int> growingVector;

    // The algorithm itself does not call vector::push_back().
    // Instead, it writes through an insertion iterator.
    //
    // back_inserter() converts an assignment such as:
    //
    // *iterator = value;
    //
    // into:
    //
    // vector.push_back(value);
    //
    // Therefore, the insertion iterator is responsible
    // for changing the container size.

    fill_n(
        back_inserter(growingVector),
        5,
        100
    );

    cout << "Vector after back_inserter(): ";
    printVector(growingVector);


    // ============================================================
    // 8. Exercise 10.9
    // Own implementation of elimDups()
    // ============================================================

    cout << "\n=== Exercise 10.9 ===" << endl;

    vector<string> words = {
        "the",
        "quick",
        "red",
        "fox",
        "jumps",
        "over",
        "the",
        "slow",
        "red",
        "turtle"
    };

    cout << "Original vector: ";

    for (const string& word : words)
    {
        cout << word << " ";
    }

    cout << endl;

    elimDups(words);

    // ============================================================
    // 9. Complete sort + unique + erase example
    // ============================================================

    cout << "\n=== Complete duplicate removal ===" << endl;

    vector<string> animals = {"cat","dog","cat","bird","dog","fish","bird"
    };

    cout << "Before: ";

    for (const string& animal : animals)
    {
        cout << animal << " ";
    }

    cout << endl;

    // Step 1: Sort the elements.
    sort(animals.begin(), animals.end());

    // Step 2: Move unique elements to the beginning.
    auto animalsEnd = unique(
        animals.begin(),
        animals.end()
    );

    // Step 3: Actually erase the unused elements.
    animals.erase(
        animalsEnd,
        animals.end()
    );

    cout << "After removing duplicates: ";

    for (const string& animal : animals)
    {
        cout << animal << " ";
    }

    cout << endl;


    return 0;
}