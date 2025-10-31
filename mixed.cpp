//
// Created by Miles Goldberger on 10/8/25.
//

#include "mixed.h"

using namespace std;


//Default Constructor, giving just integer sets fraction to 0 (denominator 1 for logic)
Mixed::Mixed(int x) {

    whole = x;
    num = 0;
    den = 1;

}
//Constructor so user can enter their own mixed number, ensures no negative or zero denominator
Mixed::Mixed(int w, int n, int d) {
    if ((n >= 0 && d > 0) || (w == 0 && d > 0)){
        whole = w;
        num = n;
        den = d;
    }
    else {
        whole = 0;
        num = 0;
        den = 1;
    }
}

//Turn mixed number into a double
double Mixed::Evaluate() const {

    //Need to make numerator and denominator doubles so I get decimal
    double result = 0;
    double n2 = num;
    double d2 = den;

    result = whole + (n2/d2);

    return result;


}

void Mixed::Simplify() {

    int divideTimes;


    //Ensure that the fraction is proper
    //Find how many times it needs to be divided to simplify
    divideTimes = num / den;

    /*If fraction needs to turn excess fraction to whole, minus the numerator that many times
    and add to whole number */
    if (divideTimes != 0 ) {
        num -= (den * divideTimes);
        whole += divideTimes;
    }


    //Simplify

    //Find GCD, start with the smallest number, check if divisible by both, and simplify
    if (num > den) {
        for (int i = num; i >= 2; i--) {
            if (den % i == 0 && num % i == 0) {
                num /= i;
                den /= i;
                break;
            }
        }
    }
    else if (den > num) {
        for (int i = den; i >= 2; i--) {
            if (num % i == 0 && den % i == 0) {
                num /= i;
                den /= i;
                break;
            }
        }
    }
}

//Turn whole number into the fraction form
void Mixed::ToFraction() {
    num += (den * whole) ;
    whole = 0;
}

//Overriding in operator to understand "# #/#" format
istream& operator>> (istream& s, Mixed& m) {
    s >> m.whole >> m.num;
    s.ignore();
    s >> m.den;

    if (m.den == 0 || (m.whole != 0 && m.num < 0)){
        m.den = 1;
        m.num = 0;
        m.whole = 0;
    }
    return s;
}

//Overriding out operator to easily print in "# #/#" format
ostream& operator<< (ostream& o, Mixed& m) {

    if (m.whole != 0) {
        o << m.whole;
        if (m.num != 0) {
            o << " " << m.num << "/" << m.den;
        }
        o << endl;
    }
    else {
        if (m.num != 0) {
            o << m.num << "/" << m.den;
        }
        else
            o << "0";
        o << endl;
    }

    return o;


}

//Overriding + opperator to easily add mixed numbers
Mixed operator+( Mixed m1,  Mixed m2) {

    Mixed result;
    int holderD;

    m1.ToFraction();
    m2.ToFraction();


    holderD = m1.den;

    m1.num *= m2.den;
    m1.den *= m2.den;

    m2.num *= holderD;
    m2.den *= holderD;

    result.num = m1.num + m2.num;
    result.den = m1.den;

    result.Simplify();
    return result;

}

//Overriding - operator to easily subtract mixed numbers
Mixed operator-( Mixed m1,  Mixed m2) {
    Mixed result;
    int holderD;

    m1.ToFraction();
    m2.ToFraction();

    holderD = m1.den;

    m1.num *= m2.den;
    m1.den *= m2.den;

    m2.num *= holderD;
    m2.den *= holderD;

    result.num = m1.num - m2.num;
    result.den = m1.den;

    result.Simplify();
    return result;

}

//Overriding * operator to easily multiply mixed numbers
Mixed operator*( Mixed m1,  Mixed m2) {

    Mixed result;



    m1.ToFraction();
    m2.ToFraction();

    result.num = m1.num * m2.num;
    result.den = m1.den * m2.den;

    result.Simplify();
    return result;
}

//Overiding / operator to easily divide mixed numbers
Mixed operator/( Mixed m1,  Mixed m2) {

    Mixed result;

    if (m2.whole == 0 && m2.num == 0)
        return 0;

    m1.ToFraction();
    m2.ToFraction();

    result.whole = 0;
    result.num = m1.num * m2.den;
    result.den = m1.den * m2.num;

    result.Simplify();
    return result;
}
//Easily increment mixed numbers (pre)
Mixed &Mixed::operator++() {

    whole++;

    return *this;

}
//Easily increment mixed numbers (post) return previous
Mixed Mixed::operator++(int){
    Mixed prev = *this;
    whole++;
    return prev;

}

//Easily decrement mixed numbers (pre)
Mixed &Mixed::operator--() {
    whole--;
    return *this;
}
//Decrement mixed numbers (post)
Mixed Mixed::operator--(int) {
    Mixed prev = *this;
    whole--;
    return prev;
}
//Overrider to greater than
bool operator>(Mixed m1, Mixed m2) {

    int placeholderD;

    //Turn to fraction for easier logic
    m1.ToFraction();
    m2.ToFraction();

    //Store denominator
    placeholderD = m1.den;

    //Make so they have common denominators
    m1.num *= m2.den;
    m1.den *= m2.den;
    m2.num *= placeholderD;
    m2.den *= placeholderD;

    //Check if numerator is greater
    if (m1.num > m2.num)
        return true;

    return false;


}
//Overrider to less than
bool operator<(Mixed m1, Mixed m2) {

    int placeholderD;
    //To fraction to simplify logic
    m1.ToFraction();
    m2.ToFraction();

    //Placehold m1 denominator
    placeholderD = m1.den;

    //Find common denominator
    m1.num *= m2.den;
    m1.den *= m2.den;
    m2.num *= placeholderD;
    m2.den *= placeholderD;

    if (m1.num < m2.num)
        return true;
    return false;


}
//Process same as above
bool operator>=(Mixed m1, Mixed m2) {

    int placeholderD;

    m1.ToFraction();
    m2.ToFraction();

    placeholderD = m1.den;

    m1.num *= m2.den;
    m1.den *= m2.den;
    m2.num *= placeholderD;
    m2.den *= placeholderD;

    if (m1.num >= m2.num)
        return true;
    return false;


}
//Process same as above
bool operator<=(Mixed m1, Mixed m2) {

    int placeholderD;

    m1.ToFraction();
    m2.ToFraction();

    placeholderD = m1.den;

    m1.num *= m2.den;
    m1.den *= m2.den;
    m2.num *= placeholderD;
    m2.den *= placeholderD;

    if (m1.num <= m2.num)
        return true;
    return false;


}





//Process same as above
bool operator==( Mixed m1, Mixed m2) {

    int holderD;

    m1.ToFraction();
    m2.ToFraction();

    holderD = m1.den;

    m1.num *= m2.den;
    m1.den *= m2.den;
    m2.num *= holderD;
    m2.den *= holderD;

    if (m1.num == m2.num) {
        return true;
    }
  return false;
}
//Process same as above
bool operator!=(Mixed m1, Mixed m2) {

    int placeholderD;

    m1.ToFraction();
    m2.ToFraction();

    placeholderD = m1.den;

    m1.num *= m2.den;
    m1.den *= m2.den;
    m2.num *= placeholderD;
    m2.den *= placeholderD;

    if (m1.num != m2.num)
        return true;
    return false;


}