#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>
#include <algorithm>

class AbstractInterpolator{
    protected: std::vector<std::pair<double,double>> data;
    private: mutable int zadnji_interval =0;
public: 
AbstractInterpolator(const std::vector<std::pair<double,double>> &data){
    this->data=data;
    std::sort(this->data.begin(),this->data.end(),[](const std::pair<double,double> &a,const std::pair<double,double> &b){
        return a.first < b.first; 
    });
    for(int i=1;i<this->data.size();i++){
        if(std::fabs(this->data[i].first - this->data[i-1].first) < 1e-12) throw std::domain_error("Invalid data set");
    }
}
virtual double operator()(double x) const =0;

protected: int Locate(double x) const{
    int n=data.size();
    if(data.empty()) throw std::domain_error("Invalid data set"); // ne pise nigdje konkretno za prazan vektor al nek se nadje
    if(x<= data[0].first) return zadnji_interval=0;
    if(x> data[n-1].first) return zadnji_interval=n;
    int i=zadnji_interval;
    if(i>0 && i<n){
        if(x>data[i-1].first && x<=data[i].first) return i;
        if(i+1<n && x>data[i].first && x<= data[i+1].first) {
            zadnji_interval=i+1;
            return zadnji_interval;
        }
        if(i-1>0 && x>data[i-2].first && x<=data[i-1].first) return zadnji_interval=i-1;
    }
    auto ite=std::lower_bound(data.begin(),data.end(),x,[](const std::pair<double,double> &par,double vrijednost){
        return par.first<vrijednost;
    });
    zadnji_interval=ite-data.begin();
    return zadnji_interval;
    
}
};
class LinearInterpolator: public AbstractInterpolator {
    public:
LinearInterpolator(const std::vector<std::pair<double,double>> &data) : AbstractInterpolator(data){
}

double operator()(double x) const override{
    int i=Locate(x);
    if(i==0) i=1;
    if(i==data.size()) i=data.size()-1;
    double x1=data[i-1].first;
    double y1=data[i-1].second;
    double x2=data[i].first;
    double y2=data[i].second;
    return y1*(x2-x)/(x2-x1)+y2*(x-x1)/(x2-x1); // s predavanja stabilnija formula
     
}  
};

class PolynomialInterpolator : public AbstractInterpolator {
    std::vector<double> koeficijenti;
public:
    PolynomialInterpolator(const std::vector<std::pair<double,double>>& data) : AbstractInterpolator(data) {
        std::vector<double> pomocni;
        int n=this->data.size();
        pomocni.resize(n);
        koeficijenti.resize(n);
        for(int i=0; i<n; i++){
            pomocni[i] = this->data[i].second;
        }
        if(n==0) return;
        koeficijenti[0] = pomocni[0];
        for(int j=1; j<n; j++) {
            for(int i=n-1; i>=j; i--) {
                pomocni[i] = (pomocni[i]-pomocni[i-1])/(this->data[i].first-this->data[i-j].first);
            }
            koeficijenti[j] = pomocni[j];
        }
    }

    double operator()(double x) const override {
        if(koeficijenti.size()==0) throw std::domain_error("Invalid data set"); // Ovo  partikularno moze biti problem iz razloga sto pristup koeficijenti.size()-1 ne bi bio validan (indeks -1)
        double rezultat = koeficijenti[koeficijenti.size()-1]; 
        for(int i=koeficijenti.size()-2;i>=0;i--) {
            rezultat = koeficijenti[i]+(x-data[i].first)*rezultat;
        }
        return rezultat;
    }

    void AddPoint(const std::pair<double,double>& p) {
        for(int i=0; i<data.size(); i++) {
            if(std::fabs(data[i].first - p.first) < 1e-12) throw std::domain_error("Invalid point");
        }
        double vrijednost = (*this)(p.first);
        double proizvod = 1;
        for(int i=0;i<data.size();i++){
            proizvod *=(p.first-data[i].first);
        }
        koeficijenti.push_back((p.second-vrijednost)/proizvod);
        data.push_back(p);
    }

    std::vector<double> GetCoefficients() const {
        int n=koeficijenti.size();
        std::vector<double> rezultat(n,0);
        std::vector<double> master(1,1);
        for(int i=0; i<n; i++) {
            for(int j=0; j<master.size(); j++){
              rezultat[j]+=koeficijenti[i]*master[j];
            }
            if(i<n-1) {
                std::vector<double> novi(master.size()+1, 0);
                for(int j=0; j<master.size(); j++) {
                    novi[j]-=data[i].first*master[j];
                    novi[j+1]+=master[j];
                }
                master = novi;
            }
        }
        return rezultat;
    }
};
class PiecewisePolynomialInterpolator : public AbstractInterpolator {
int order;
public:
PiecewisePolynomialInterpolator(const std::vector<std::pair<double,double>> &data,int order) : AbstractInterpolator(data),order(order){
    if(order<=0 || order>= this->data.size()) throw std::domain_error("Invalid order");
}
double operator()(double x) const override {
    int podinterval=Locate(x);
    if(podinterval==0) podinterval=1;
    if(podinterval==data.size()) podinterval=data.size()-1;

    
    int pocetak=podinterval-(order+1)/2;
    if(pocetak<0) pocetak=0;
    if(pocetak+order>=data.size()) pocetak=data.size()-order-1;
    double suma=0;
    for(int j=pocetak;j<=pocetak+order;j++){
        double proizvod=data[j].second;
        for(int m=pocetak;m<=pocetak+order;m++){
            if(m!=j){
                proizvod*=(x-data[m].first)/(data[j].first-data[m].first);
            }
        }
        suma+=proizvod;
    }
    return suma;    
}
};
class SplineInterpolator : public AbstractInterpolator {
    std::vector<double> drugi_izvodi; // pomocni
    
    public:
    SplineInterpolator(const std::vector<std::pair<double,double>> &data) : AbstractInterpolator(data){
        int n=this->data.size();
        if(n<2) throw std::domain_error("Invalid data set");
        std::vector<double> donja(n,0);
        std::vector<double> glavna(n,0);
        std::vector<double> gornja(n,0);
        std::vector<double> desna(n,0);
        drugi_izvodi.resize(n, 0);
        glavna[0]=1;
        glavna[n-1]=1;

        for(int i=1;i<n-1;i++) {
            double h1=this->data[i].first-this->data[i-1].first;
            double h2=this->data[i+1].first-this->data[i].first;

            donja[i]=h1;
            glavna[i]=2*(h1 + h2);
            gornja[i]=h2;

            desna[i]=6*((this->data[i+1].second-this->data[i].second)/h2-(this->data[i].second-this->data[i-1].second)/h1);
        }

        for(int i=1;i<n;i++) {
            double faktor=donja[i]/glavna[i-1];
            glavna[i]-=faktor*gornja[i-1];
            desna[i]-=faktor*desna[i-1];
        }

        drugi_izvodi[n-1]=desna[n-1]/glavna[n-1];

        for(int i=n-2;i>=0;i--) {
            drugi_izvodi[i]=(desna[i]-gornja[i]*drugi_izvodi[i+1])/glavna[i];
        }
    }
    
        double operator()(double x) const override {
        int i=Locate(x);

        if(i==0) i=1;
        if(i==data.size()) i=data.size()-1;

        double x1=data[i-1].first;
        double x2=data[i].first;

        double y1=data[i-1].second;
        double y2=data[i].second;

        double h=x2-x1;

        double M1=drugi_izvodi[i-1];
        double M2=drugi_izvodi[i];
        double a=x2-x;
        double b=x-x1;

        return M1*a*a*a/(6*h)+M2*b*b*b/(6*h)+(y1-M1*h*h/6)*a/h+(y2-M2*h*h/6)*b/h; // bolje mnoziti tri puta stepen nego std::pow
    }       
};
class BarycentricInterpolator : public AbstractInterpolator {
    int order;
    std::vector<double> tezine_koef;
    public:
    BarycentricInterpolator(const std::vector<std::pair<double,double>> &data,int order) : AbstractInterpolator(data),order(order){
        if(order<0 || order>this->data.size()) throw std::domain_error("Invalid order");
        int n=this->data.size();
        tezine_koef.resize(n,0);
        for(int i=0;i<n;i++) {
            int pocetak=i-order;
            if(pocetak<0) pocetak = 0;

            int kraj= i;
            if(kraj>n-order-1) kraj=n-order-1;

            for(int k=pocetak;k<=kraj;k++) {
                double p = 1;
                for(int j=k;j<=k+order;j++) {
                    if(j!=i) {
                        p/=(this->data[i].first-this->data[j].first);
                    }
                }
                if(k%2!=0)p=-p;
                tezine_koef[i]+=p;
            }
        }
    }
    double operator()(double x) const override {
        double p=0;
        double q=0;
        for(int i=0;i<data.size();i++) {
            if(std::fabs(x-data[i].first) < 1e-12) return data[i].second;
            double u=tezine_koef[i]/(x-data[i].first);
            p+=u*data[i].second;
            q+=u;
        }
        return p/q;
    }
    std::vector<double> GetWeights() const {
        return tezine_koef;
    }
    
};
class TrigonometricInterpolator : public AbstractInterpolator {

    double omega;
    std::vector<double> alfa;
    public:
    TrigonometricInterpolator(const std::vector<std::pair<double,double>> &data) : AbstractInterpolator(data) {
        int n=this->data.size();
        if(n<2) throw std::domain_error("Invalid data set");

        if(std::fabs(this->data[0].second - this->data[n-1].second) >= 1e-12) throw std::domain_error("Function is not periodic");
        double T=this->data[n-1].first-this->data[0].first;
        omega=2*acos(-1)/T;
        if(n%2!=0) {   // racunamo alfa samo ako je n neparan sa modificiranom gausovom
            alfa.resize(n-1,0);
            for(int i=0;i<n-1;i++) {
                double suma=0;

                for(int j=0;j<n-1;j++) {
                    if(j!=i) suma+=this->data[j].first;
                }
                alfa[i]=-suma;
            }
        }
    }

    double operator()(double x) const override {
        int n = data.size();
        double suma = 0;
        int broj = n-1; // bez zadnje tacke zbog periodicnosti
        for(int k=0;k<broj;k++) {
            if(std::fabs(x-data[k].first) < 1e-12) return data[k].second;
            double proizvod=1;
 
            if(n%2==0) { // gausova za parno n
                for(int j=0;j<broj;j++) {
                    if(j!=k) {
                        proizvod *=sin(omega/2*(x-data[j].first)) / sin(omega/2*(data[k].first-data[j].first));
                    }
                }
            }
            else {   
                proizvod =sin(omega/2 *(x-alfa[k]))/sin(omega/2*(data[k].first-alfa[k]));
                for(int j=0;j<broj;j++) {
                    if(j!=k) {
                        proizvod *=sin(omega/2 * (x-data[j].first))/sin(omega/2 * (data[k].first-data[j].first));
                    }
                }
            }
            suma+=data[k].second*proizvod;
        }

        if(std::fabs(x-data[n-1].first) < 1e-12) return data[n-1].second;
        return suma;
    }
};




int main() {
    // Polinomski
    {
    std::vector<std::pair<double,double>> tacke;
    for(double x=-2;x<=2;x+=1) {
    tacke.push_back({x,x*x*x-2*x+1});
    }
    PolynomialInterpolator p(tacke);
    double x=0.5;
    std::cout << "Dobijeno: "<< p(x) << std::endl;
    std::cout << "Tacno: " << x*x*x - 2*x + 1 << std::endl;
    }

    // PRIRODNI
    {
    std::vector<std::pair<double,double>> tacke;
    for(double x=0;x<=3.14;x +=0.2) {
     tacke.push_back({x, sin(x)});
    }
    tacke.push_back({3.14, sin(3.14)});
    SplineInterpolator s(tacke);
    double x=1.25;
    std::cout << "Dobijeno: " << s(x) << std::endl;
    std::cout << "Tacno: " << sin(x) << std::endl;

    }

    // Linearni
    {
    std::vector<std::pair<double,double>> tacke;
    for(double x=0;x<=3.14;x+=0.05) {
      tacke.push_back({x, sin(x)});
    }
   LinearInterpolator l(tacke);
   double x=1.25;
   std::cout << "Dobijeno: " << l(x) << std::endl;
   std::cout << "Tacno: " << sin(x) << std::endl;

    }

   // polinom po polinom
   {
   std::vector<std::pair<double,double>> tacke;
   for(double x=0;x<=3.14;x+=0.2) {
     tacke.push_back({x, sin(x)});
    }
    PiecewisePolynomialInterpolator p(tacke, 3);
    double x=1.25;
    std::cout << "Dobijeno: " << p(x) << std::endl;
    std::cout << "Tacno: " << sin(x) << std::endl;

    }

    // Baricentricna
    {
    std::vector<std::pair<double,double>> tacke;
    for(double x=0;x<=3.14;x+= 0.2) {
    tacke.push_back({x, sin(x)});
    }
    BarycentricInterpolator b(tacke, 3);
    double x=1.25;
    std::cout << "Dobijeno: " << b(x) << std::endl;
    std::cout << "Tacno: " << sin(x) << std::endl;
    std::vector<double> tezine = b.GetWeights();
    for(int i=0;i<tezine.size();i++)
    std::cout << tezine[i] << " ";
    

    }

    // Trigonometrijska
    {
    std::vector<std::pair<double,double>> tacke;
    int n = 10;
    double pi = acos(-1);
    for(int i=0;i<n;i++) {
        double x=2*pi*i/(n-1);
        double y=sin(2*x)+0.5*cos(3*x);
        tacke.push_back({x, y});
    }
    tacke[n-1].second = tacke[0].second;
    TrigonometricInterpolator t(tacke);
    double x=1.25;
    std::cout << "Dobijeno: " << t(x) << std::endl;
    std::cout << "Tacno: " << sin(2*x) + 0.5*cos(3*x) << std::endl;

    }
}
