#include <iostream>
#include <cmath>
#include <stdexcept>
#include <utility>
#include <limits>
#include <functional>

template <typename FunType>
std::pair<double, bool> Izracunaj(FunType f,double x0,double h,double eps,int nmax) {
    double P[30][30] = {};
    for (int i=0;i<nmax;i++) {
        double hi=h;
        for (int k=0;k<i;k++) hi/=2;
        P[i][0]=f(x0+hi);
        for (int j=1;j<=i;j++) {
            double faktor=2; // izbjegavanje pow
            for (int k=1;k<j;k++) faktor*=2;
            P[i][j]=(faktor*P[i][j-1]-P[i-1][j-1])/(faktor-1);
        }
        if (i>0 && std::abs(P[i][i]-P[i-1][i-1])<eps)
            return {P[i][i],true};
    }
    return {P[nmax-1][nmax-1], false};
}

template <typename FunType>
std::pair<double,bool> Limit(FunType f,double x0,double h=0,double eps=1e-8,double nmax=20){
    if(eps<=0 || nmax<3 || nmax>30 || !std::isfinite(eps) || !std::isfinite(nmax) || std::abs(std::floor(nmax) - nmax) > 1e-12 || !std::isfinite(h) || std::isnan(x0)){
        throw std::domain_error("Invalid parameters");
    }

    if (std::isinf(x0)) {
        auto g=[f](double x) { return f(1/x);};

        if(std::abs(h) < 1e-12) h=0.001;

        if (x0>0) h=std::abs(h);
        else h=-std::abs(h);

        return Izracunaj(g,0,h,eps,(int)nmax);
    }

    if(std::abs(h)<1e-12){
        h=0.001;
        if(std::abs(x0)>1) h*=std::abs(x0);
    }

    return Izracunaj(f,x0,h,eps,(int)nmax);
}
int main(){
      try {
        auto r1 = Limit([](double x) {return std::sin(x)/x;}, 0);
        std::cout << "sin(x)/x = " << r1.first << " Tacnost: " << r1.second << '\n';
        
        auto r2 = Limit([](double x) {return (1-std::cos(x))/(x*x);}, 0);
        std::cout << "(1-cos(x))/x^2 = " << r2.first << " Tacnost: " << r2.second << '\n';

        auto r3 = Limit([](double x) {return x*x+3*x+1;}, 2);
        std::cout << "x^2+3x+1 = " << r3.first << " Tacnost: " << r3.second << '\n';
        
        auto r4 = Limit([](double x) {return 1/x;}, std::numeric_limits<double>::infinity());
        std::cout << "1/x za x -> +beskonacno = " << r4.first << " Tacnost: " << r4.second << '\n';

        auto r5 = Limit([](double x) {return std::pow(1 + 1/x, x);}, std::numeric_limits<double>::infinity());
        std::cout << "(1+1/x)^x za x -> +beskonacno = " << r5.first << " Tacnost: " << r5.second << '\n';

        auto r6 = Limit([](double x) {return (std::exp(x)-1)/x;}, 0);
        std::cout << "(e^x-1)/x = " << r6.first << " Tacnost: " << r6.second << '\n';

        auto r7 = Limit([](double x) {return (std::tan(x)-x)/(x*x*x);}, 0);
        std::cout << "(tan(x)-x)/x^3 = " << r7.first << " Tacnost: " << r7.second << '\n';

        auto r8 = Limit([](double x) {return (2*x*x+3*x-1)/(x*x+5);}, -std::numeric_limits<double>::infinity());
        std::cout << "(2x^2+3x-1)/(x^2+5) za x -> -beskonacno = " << r8.first << " Tacnost: " << r8.second << '\n';

        auto r9 = Limit([](double x) {return std::sin(1/x);}, 0);
        std::cout << "sin(1/x) = " << r9.first << " Tacnost: " << r9.second << '\n';

        auto r10 = Limit([](double x) {return std::abs(x)/x;}, 0, -0.1);
        std::cout << "|x|/x slijeva = " << r10.first << " Tacnost: " << r10.second << '\n';
    }
    catch (const std::domain_error& e) {
        std::cout << e.what();
    }
    return 0;
}
