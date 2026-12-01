#include "Matrix.hpp"
#include "randomgen.hpp"
#include <iostream>
using namespace std;


int main(void){

    Matrix<double> m(3,4);
    Matrix<double> j(4,5);
    RandomGen gen;

    m.randomize(gen,0,1);
    j.randomize(gen,3,6);

    print_m(m);
    print_m(j);
    print_m(m+2);
    return 0;
}