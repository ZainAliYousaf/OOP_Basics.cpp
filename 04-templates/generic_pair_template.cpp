#include <iostream>

using namespace std;

//class Counter
//{
//private:
//    int count; // Attribute to store the count
//
//public:
//    // Constructors
//    Counter() : count(0) {}                 // Default constructor
//    Counter(int initialCount) : count(initialCount) {} // Parameterized constructor
//    Counter( Counter &other) : count(other.count) {} // Copy constructor
//
//    // Arithmetic assignment operator +=
//    Counter& operator+=(const Counter &other)
//    {
//        this->count += other.count;
//        return *this;
//    }
//
//    // Decrement operators
//    Counter operator--(int) // Post-decrement
//    {
//        Counter temp(*this);
//        this->count--;
//        return temp;
//    }
//
//    Counter& operator--()   // Pre-decrement
//    {
//        --this->count;
//        return *this;
//    }
//
//    // Getter for count (for demonstration purposes)
//    int getCount() const
//    {
//        return this->count;
//    }
//};
//
//int main()
//{
//    Counter c1;               // count should be 0 for c1
//    Counter c2(13);           // count should be 12 for c2
//    Counter c3(c2);           // count for c3 should be same as count for c2
//
//    cout << "Initial counts:" << endl;
//    cout << "c1: " << c1.getCount() << endl;
//    cout << "c2: " << c2.getCount() << endl;
//    cout << "c3: " << c3.getCount() << endl;
//
//    c1 += c2;                 // c1 should now be 12
//    cout << "\nAfter c1 += c2:" << endl;
//    cout << "c1: " << c1.getCount() << endl;
//
//    c1 = c2--;                // c1 should be 12, c2 should be 11
//    cout << "\nAfter c1 = c2--:" << endl;
//    cout << "c1: " << c1.getCount() << endl;
//    cout << "c2: " << c2.getCount() << endl;
//
//    c1 = --c2;                // c2 should be 10, and c1 should now also be 10
//    cout << "\nAfter c1 = --c2:" << endl;
//    cout << "c1: " << c1.getCount() << endl;
//    cout << "c2: " << c2.getCount() << endl;
//
//    return 0;
//}

template <typename T1, typename T2>
class Pair {
private:
    T1 first;
    T2 second;
public:
    Pair(T1 a, T2 b) : first(a), second(b) {}
    T1 getFirst() {
        return first;
    }
    T2 getSecond() {
        return second;
    }
};

int main() {
    Pair<int, double> p(1, 2.5);
    cout << "First: " << p.getFirst() << ", Second: " << p.getSecond() << endl;
    return 0;
}


