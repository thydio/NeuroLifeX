#include "Matrix.hpp"
#include "randomgen.hpp"
#include <iostream>
using namespace std;


int main(void){

    Matrix<double> m(3,4);
    Matrix<double> j(3,1);
    RandomGen gen;

    m.randomize(gen,-1,1);
    j.randomize(gen,-1,1);
    print_m(m);
    print_m(j);
    m = m + j;
    print_m(m);
    Relu(m);
    print_m(m);

    return 0;
}