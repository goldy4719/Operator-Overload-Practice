// Miles Goldberger

/* Created a header and cpp file of class Mixed that enables a user to create
 * and store a mixed number.
 *
 * I included abilities to get the decimal value, make an improper fraction, and
 * return to a proper fraction. I also created many different operator overloads
 * so that the user can easily use the code (+, -. *, /, ==, !=, >.......)

*/



#include <iomanip>

using namespace std;
/*Class to hold mixed numebrs, with ability to turn to decimal,
 *simplify, and overloading of most operators for easy use*/
class Mixed {

    //Friend operato overriders
    friend istream& operator>> (istream& s, Mixed& m);
    friend ostream& operator<< (ostream& s, Mixed& m);
    friend Mixed operator+ ( Mixed m1,  Mixed m2);
    friend Mixed operator- ( Mixed m1,  Mixed m2);
    friend Mixed operator* (Mixed m1, Mixed m2);
    friend Mixed operator/ ( Mixed m1,  Mixed m2);
    friend bool operator<( Mixed m1,  Mixed m2);
    friend bool operator>( Mixed m1, Mixed m2);
    friend bool operator<=( Mixed m1, Mixed m2);
    friend bool operator>=( Mixed m1, Mixed m2);
    friend bool operator==( Mixed m1, Mixed m2);
    friend bool operator!=( Mixed m1, Mixed m2);


public:
    //Default operator
    Mixed(int x = 0);
    //Fully customisable operator
    Mixed(int w, int n, int d);

    //Returns mixed number as deciaml
    double Evaluate() const;
    //Turns mixed number to sole fraction
    void ToFraction();
    //Turns mixed number to proper fraction and simplifies
    void Simplify();

    //More override operators
    Mixed& operator++();
    Mixed operator++(int);

    Mixed& operator--();
    Mixed operator--(int);

private:
    //Whole number, numerator, and decimal
    int whole;
    int num;
    int den;



};

