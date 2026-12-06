#include "Matrix.hpp"
#include "activations.hpp"
#include "utils.hpp"
#include "randomgen.hpp"
#include <iostream>
using namespace std;


int main(void){

    Matrix<double> m(3,4);
    Matrix<double> j(4,5);
    Matrix<double> md(3,4);
    RandomGen gen;

    m.randomize(gen,-10,10);
    j.randomize(gen,-10,10);

    
    sgmid(m);

    md = dsgmid_fromoutput(m);

    print_m(m);
    print_m(md + j);
    return 0;
}