#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>
#include <algorithm>

class Vector{

    std::vector<double> a;

    public:

    explicit Vector(int n){
        if(n<=0) throw std::range_error("Bad dimension");
        a.resize(n);
    }

    Vector(std::initializer_list<double> l) : a(l) {
        if(l.size()==0) throw std::range_error("Bad dimension");
    }
    int NElems() const {
        return a.size();
    }
    double &operator[](int i){
        return a[i];
    } 

    double operator[](int i) const{
        return a[i];
    }; 
    double &operator()(int i){
        if(i<1 || i>a.size()) throw std::range_error("Invalid index");
        return a[i-1];
    } 
    double operator()(int i) const{
        if(i<1 || i>a.size()) throw std::range_error("Invalid index");
        return a[i-1];
    } 
    double Norm() const {
        double suma=0;
        for(int i=0;i<a.size();i++){
            suma+=(a[i]*a[i]);
        }
        return std::sqrt(suma);
    }

    friend double VectorNorm(const Vector &v){
        double suma=0;
        for(int i=0;i<v.NElems();i++){
            suma+=(v[i]*v[i]);
        }
        suma=sqrt(suma);
        return suma;
    }

    double GetEpsilon() const{
        return 10*Norm()*std::numeric_limits<double>::epsilon();
    }

    void Print(char separator = '\n', double eps = -1) const{
         bool poziva=false;
        if(eps>=0) poziva=true;

        for(int i=0;i<NElems();i++) {
            double vrijednost=a[i];

            if(!poziva) {
                if(std::abs(vrijednost)<GetEpsilon())
                    vrijednost=0;
            } else {
                if(std::abs(vrijednost)<eps)
                    vrijednost=0;
            }

            if(separator!='\n' && i>0) std::cout << separator; // prvi element
            std::cout << vrijednost;

            if(separator == '\n') std::cout << separator; // funkcionise za zadnji
        }

    }
    friend void PrintVector(const Vector &v, char separator = '\n', double eps = -1) {
        bool poziva=false;
        if(eps>=0) poziva=true;

        for(int i=0;i<v.NElems();i++) {
            double vrijednost=v[i];

            if(!poziva) {
                if(std::abs(vrijednost)<v.GetEpsilon())
                    vrijednost=0;
            } else {
                if(std::abs(vrijednost)<eps)
                    vrijednost=0;
            }

            if(separator!='\n' && i > 0) std::cout << separator; // prvi element
            std::cout << vrijednost;

            if(separator == '\n') std::cout << separator; // funkcionise za zadnji
        }


    }
    friend Vector operator +(const Vector &v1, const Vector &v2){
        if(v1.NElems()!=v2.NElems()) throw std::domain_error("Incompatible formats");
        Vector pomocni(v1.NElems());
        for(int i=0;i<v1.NElems();i++){
            pomocni[i]=v1[i]+v2[i];
    }
    return pomocni;

    }
    Vector &operator +=(const Vector &v){
        if(NElems()!=v.NElems()) throw std::domain_error("Incompatible formats");
        for(int i=0;i<a.size();i++){
            a[i]+=v[i];
        }
        return *this;
    }
    friend Vector operator -(const Vector &v1, const Vector &v2){
        if(v1.NElems()!=v2.NElems()) throw std::domain_error("Incompatible formats");
        Vector pomocni(v1.NElems());
        for(int i=0;i<v1.NElems();i++){
            pomocni[i]=v1[i]-v2[i];
        }
        return pomocni;
    }
    Vector &operator -=(const Vector &v){
        if(NElems()!=v.NElems()) throw std::domain_error("Incompatible formats");
        for(int i=0;i<a.size();i++){
            a[i]-=v[i];
        }

        return *this;
    }


    friend Vector operator *(double s, const Vector &v){
        Vector pomocni(v.NElems());
        for(int i=0;i<v.NElems();i++){
            pomocni[i]=v[i]*s;
        }
        return pomocni;
    }
    friend Vector operator *(const Vector &v, double s){
        Vector pomocni(v.NElems());
        for(int i=0;i<v.NElems();i++){
            pomocni[i]=v[i]*s;
        }
        return pomocni;
    } 
    Vector &operator *=(double s){
        for(int i=0;i<a.size();i++){
            a[i]*=s;
        }
        return *this;
    }
    friend double operator *(const Vector &v1, const Vector &v2){
        if(v1.NElems()!=v2.NElems()) throw std::domain_error("Incompatible formats");
        double suma=0;
        for(int i=0;i<v1.NElems();i++){
        suma+=(v1[i]*v2[i]);
        }
        return suma;
    }
    friend Vector operator /(const Vector &v, double s){
        if(std::abs(s)<=0) throw std::domain_error("Division by zero");
        Vector pomocni(v.NElems());
        for(int i=0;i<v.NElems();i++){
            pomocni[i]=v[i]/s;
        }

        return pomocni;
    } 
    Vector &operator /=(double s){
        if(std::abs(s)<=0) throw std::domain_error("Division by zero");
        for(int i=0;i<NElems();i++){
            a[i]/=s;
        }
        return *this;
    }
    void Chop(double eps=-1){
        if(eps<0) eps=GetEpsilon();
        for(int i=0;i<NElems();i++){
            if(std::abs(a[i])<eps) a[i]=0;
        }

    }
    bool EqualTo(const Vector &v, double eps=-1) const{
        if(NElems()!= v.NElems()) return false;
        if(eps<0) eps=GetEpsilon();
        for(int i=0;i<NElems();i++){
            if(std::abs(a[i]-v[i])>eps) return false;
        }
        return true;
    }
    
    



};

class Matrix{

    std::vector<std::vector<double>> b;

    public:
    Matrix(int m, int n){
        if(m<=0 || n<=0) throw std::range_error("Bad dimension");
        b.resize(m,std::vector<double>(n,0));
    }
    Matrix(const Vector &v){
        b.resize(v.NElems(),std::vector<double>(1));
        for(int i=0;i<b.size();i++){
            b[i][0]=v[i];
        }
    }

    Matrix(std::initializer_list<std::vector<double>> l) :b(l){
        if(l.size()==0 || l.begin()->size()==0) throw std::range_error("Bad dimension");
        int x=l.begin()->size();
        for(const auto &v :l){
            if(v.size()!=x) throw std::logic_error("Bad matrix"); 
        }

    }
    int NRows() const{
        return b.size();
    }
    int NCols() const{
        return b[0].size();
    }
    double *operator[](int i){
        return b[i].data();
    }
    const double *operator[](int i) const{
        return b[i].data();
    }
    double &operator()(int i, int j){
        if(i<1 || i>NRows() || j<1 || j>NCols()) throw std::range_error("Invalid index");
        return b[i-1][j-1]; 
    }
    double operator()(int i, int j) const{
        if(i<1 || i>NRows() || j<1 || j>NCols()) throw std::range_error("Invalid index");
        return b[i-1][j-1]; 
    }
    double Norm() const{
        double suma=0;
        for(int i=0;i<NRows();i++){
            for(int j=0;j<NCols();j++){
                suma+=(b[i][j]*b[i][j]);
            }
        }
        return std::sqrt(suma);
    }
    friend double MatrixNorm(const Matrix &m){
        double suma=0;
        for(int i=0;i<m.NRows();i++){
            for(int j=0;j<m.NCols();j++){
                suma+=(m[i][j]*m[i][j]);
            }
        }
        return std::sqrt(suma);
    }
    double GetEpsilon() const{
        return 10*Norm()*std::numeric_limits<double>::epsilon();
    }
    void Print(int width = 10, double eps = -1) const{
        double prag=0;
        if(eps<0) prag=GetEpsilon();
        else prag=eps;
        for(int i=0;i<NRows();i++){
           for(int j=0;j<NCols();j++){
              double vrijednost=b[i][j];
              if(std::abs(vrijednost)<prag) vrijednost=0;
              std::cout << " " << std::setw(width-1) << vrijednost;
            }
        std::cout<< std::endl;
        }
    }
    friend void PrintMatrix(const Matrix &m, int width = 10, double eps = -1){
        double prag=0;
        if(eps<0) prag=m.GetEpsilon();
        else prag=eps;
        for(int i=0;i<m.NRows();i++){
            for(int j=0;j<m.NCols();j++){
                double vrijednost=m[i][j];
                if(std::abs(vrijednost)<prag) vrijednost=0;
                std::cout << " " << std::setw(width-1) << vrijednost;
            }
            std::cout<< std::endl;
        }
    }
    friend Matrix operator +(const Matrix &m1, const Matrix &m2){
        if(m1.NRows()!=m2.NRows() || m1.NCols()!=m2.NCols()) throw std::domain_error("Incompatible formats");
        Matrix pomocna(m1.NRows(),m2.NCols());
        for(int i=0;i<m1.NRows();i++){
            for(int j=0;j<m1.NCols();j++){
                pomocna[i][j]=m1[i][j]+m2[i][j];
            }
        }
        return pomocna;
    }
    Matrix &operator +=(const Matrix &m){
        if(NRows()!=m.NRows() || NCols()!=m.NCols()) throw std::domain_error("Incompatible formats");

        for(int i=0;i<NRows();i++){
            for(int j=0;j<NCols();j++){
                b[i][j]+=m[i][j];
            }
        }
        return *this;
    }
    friend Matrix operator -(const Matrix &m1, const Matrix &m2){
        if(m1.NRows()!=m2.NRows() || m1.NCols()!=m2.NCols()) throw std::domain_error("Incompatible formats");
        Matrix pomocna(m1.NRows(),m2.NCols());
        for(int i=0;i<m1.NRows();i++){
            for(int j=0;j<m2.NCols();j++){
                pomocna[i][j]=(m1[i][j]-m2[i][j]);
            }
        }
        return pomocna;
    }
    Matrix &operator -=(const Matrix &m){
        if(NRows()!=m.NRows() || NCols()!=m.NCols()) throw std::domain_error("Incompatible formats");
        for(int i=0;i<NRows();i++){
            for(int j=0;j<NCols();j++){
                b[i][j]-=m[i][j];
            }
        }
        return *this;
    }
    friend Matrix operator *(double s, const Matrix &m){
        Matrix pomocna(m.NRows(),m.NCols());
        for(int i=0;i<m.NRows();i++){
            for(int j=0;j<m.NCols();j++){
                pomocna[i][j]=m[i][j]*s;
            }
        }
        return pomocna;
    }
    friend Matrix operator *(const Matrix &m, double s){
        Matrix pomocna(m.NRows(),m.NCols());
        for(int i=0;i<m.NRows();i++){
            for(int j=0;j<m.NCols();j++){
                pomocna[i][j]=m[i][j]*s;
            }
        }
        return pomocna;
    }
    Matrix &operator *=(double s){
        for(int i=0;i<NRows();i++){
            for(int j=0;j<NCols();j++){
                b[i][j]*=s;
            }
        }
        return *this;
    }
    friend Matrix operator *(const Matrix &m1, const Matrix &m2){
        if(m1.NCols()!=m2.NRows()) throw std::domain_error("Incompatible formats");
        Matrix pomocna(m1.NRows(),m2.NCols());
        for(int i=0;i<m1.NRows();i++){
            for(int j=0;j<m2.NCols();j++){
                for(int k=0;k<m1.NCols();k++){
                    pomocna[i][j]+=m1[i][k]*m2[k][j];
                }
            }
        }
        return pomocna;
    }
    Matrix &operator *=(const Matrix &m){
        if(NCols()!=m.NRows()) throw std::domain_error("Incompatible formats");
        Matrix pomocna(NRows(),m.NCols());
        for(int i=0;i<NRows();i++){
            for(int j=0;j<m.NCols();j++){
                for(int k=0;k<NCols();k++){
                    pomocna[i][j]+=b[i][k]*m[k][j];
                }
            }
        }
        b=pomocna.b; 
        return *this;

    }
    friend Vector operator *(const Matrix &m, const Vector &v){
        if(m.NCols()!=v.NElems()) throw std::domain_error("Incompatible formats");
        Vector pomocni(m.NRows());
        for(int i=0;i<m.NRows();i++){
            double suma=0;
            for(int j=0;j<m.NCols();j++){
                suma+=m[i][j]*v[j];
            }
            pomocni[i]=suma;
        }
        return pomocni;
    }

    friend Matrix Transpose(const Matrix &m){
        Matrix pomocna(m.NCols(),m.NRows());
        for(int i=0;i<m.NRows();i++){
            for(int j=0;j<m.NCols();j++){
                pomocna[j][i]=m[i][j];
            }
        }
        return pomocna;
    }
    void Transpose(){
        bool kvadratna=false;
        if(NRows()==NCols()) kvadratna=true;
        if(kvadratna){
            for(int i=0;i<NRows();i++){
                for(int j=i+1;j<NCols();j++){
                    std::swap(b[i][j],b[j][i]);
                }
            }
        }else{
            Matrix pomocna(NCols(),NRows());
            for(int i=0;i<NRows();i++){
                for(int j=0;j<NCols();j++){
                    pomocna[j][i]=b[i][j];
                }
            }
            b=pomocna.b;

        }
    }
    void Chop(double eps = -1){
        if(eps<0) eps=GetEpsilon();
        for(int i=0;i<NRows();i++){
            for(int j=0;j<NCols();j++){
                if(std::abs(b[i][j])<eps){
                    b[i][j]=0;
                }
            }
        }
    }
    bool EqualTo(const Matrix &m, double eps = -1) const{
        if(NRows()!= m.NRows() || NCols() != m.NCols()) return false;
        if(eps<0) eps=GetEpsilon();
        for(int i=0;i<NRows();i++){
            for(int j=0;j<NCols();j++){
                if(std::abs(b[i][j]-m[i][j])>eps)
                return false;
            }
        }
        return true;
    }
    friend Matrix LeftDiv(Matrix m1,Matrix m2){
        if(m1.NRows()!=m1.NCols()) throw std::domain_error("Divisor matrix is not square");
        if(m1.NRows()!=m2.NRows()) throw std::domain_error("Incompatible formats");
        int n=m1.NRows();
        int p=m2.NCols();
        double eps=m1.GetEpsilon();

        for(int k=0;k<n;k++){
           int pivot=k;
           for(int i=k+1;i<n;i++){
               if(std::abs(m1[i][k])>std::abs(m1[pivot][k])) pivot=i;
            }
            if(std::abs(m1[pivot][k])<=eps) throw std::domain_error("Divisor matrix is singular");
            if(pivot!=k){
               for(int j=0;j<n;j++){
                  std::swap(m1[k][j],m1[pivot][j]);
               }
                for(int j=0;j<p;j++){
                std::swap(m2[k][j],m2[pivot][j]);
                }
            }
        for(int i=k+1;i<n;i++){
            double faktor=m1[i][k]/m1[k][k];
            for(int j=k;j<n;j++){
                m1[i][j]-=faktor*m1[k][j];
            }
            for(int j=0;j<p;j++){
                m2[i][j]-=faktor*m2[k][j];
            }
        }
        }
        Matrix x(n,p);
        for(int j=0;j<p;j++){
           for(int i=n-1;i>=0;i--){
               double suma=m2[i][j];
                for(int k=i+1;k<n;k++){
                 suma-=m1[i][k]*x[k][j];
                }
            x[i][j]=suma/m1[i][i];
            }
        }
        return x;
    }
    friend Vector LeftDiv(Matrix m,Vector v){
    if(m.NRows()!=m.NCols()) throw std::domain_error("Divisor matrix is not square");
    if(m.NRows()!=v.NElems()) throw std::domain_error("Incompatible formats");
    int n=m.NRows();
    double eps=m.GetEpsilon();
    for(int k=0;k<n;k++){
        int pivot=k;
        for(int i=k+1;i<n;i++){
            if(std::abs(m[i][k])>std::abs(m[pivot][k])) pivot=i;
        }
        if(std::abs(m[pivot][k])<=eps) throw std::domain_error("Divisor matrix is singular");
        if(pivot!=k){
            for(int j=0;j<n;j++){
                std::swap(m[k][j],m[pivot][j]);
            }
            std::swap(v[k],v[pivot]);
        }
        for(int i=k+1;i<n;i++){
            double faktor=m[i][k]/m[k][k];
            for(int j=k;j<n;j++)
                m[i][j]-=faktor*m[k][j];
            v[i]-=faktor*v[k];
        }
    }

    Vector x(n);
    for(int i=n-1;i>=0;i--){
        double suma=v[i];
        for(int j=i+1;j<n;j++){
            suma-=m[i][j]*x[j];
        }
        x[i]=suma/m[i][i];
    }
    return x;
    } 
friend Matrix operator /(const Matrix &m, double s){
    if(s==0) throw std::domain_error("Division by zero");
    Matrix pomocna(m.NRows(),m.NCols());
    for(int i=0;i<m.NRows();i++){
        for(int j=0;j<m.NCols();j++){
            pomocna[i][j]=m[i][j]/s;
        }
    }
    return pomocna;
}
Matrix &operator /=(double s){
    if(s==0) throw std::domain_error("Division by zero");
    for(int i=0;i<NRows();i++){
        for(int j=0;j<NCols();j++){
            b[i][j]/=s;
        }
    }
    return *this;
}
friend Matrix operator /(Matrix m1, Matrix m2){
    if(m2.NRows()!=m2.NCols()) throw std::domain_error("Divisor matrix is not square");
    if(m1.NCols()!=m2.NRows()) throw std::domain_error("Incompatible formats");
    try{
        m2.Invert();
    }
    catch(std::domain_error &){
        throw std::domain_error("Divisor matrix is singular");
    }
    return m1*m2;
}
Matrix &operator /=(Matrix m){
    *this=*this/m;
    return *this;
}
   
double Det() const{
    if(NRows()!=NCols()) throw std::domain_error("Matrix is not square");
    Matrix pomocnamat(*this);
    int n=NRows();
    double det=1;

    for(int k=0;k<n;k++){
        int pivot=k;
        for(int i=k+1;i<n;i++){
            if(std::abs(pomocnamat[i][k])>std::abs(pomocnamat[pivot][k])) pivot=i;
        }
        if(std::abs(pomocnamat[pivot][k]) <= GetEpsilon()) return 0;
        if(pivot!=k){
            for(int j=0;j<n;j++)
                std::swap(pomocnamat[k][j],pomocnamat[pivot][j]);
            det=-det;
        }
        det*=pomocnamat[k][k];
        for(int i=k+1;i<n;i++){
            double faktor=pomocnamat[i][k]/pomocnamat[k][k];

            for(int j=k+1;j<n;j++)
                pomocnamat[i][j]-=faktor*pomocnamat[k][j];

            pomocnamat[i][k]=0;
        }
    }

    return det;
    }
friend double Det(Matrix m){
        return m.Det();
    }
void Invert(){
    if(NRows()!=NCols()) throw std::domain_error("Matrix is not square");
    int n=NRows();
    double eps=GetEpsilon();
    Matrix pomocna(n,2*n);
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++)
            pomocna[i][j]=b[i][j];
        pomocna[i][n+i]=1;
    }
    for(int k=0;k<n;k++){
        int pivot=k;
        for(int i=k+1;i<n;i++){
            if(std::abs(pomocna[i][k])>std::abs(pomocna[pivot][k])) pivot=i;
        }
        if(std::abs(pomocna[pivot][k])<=eps) throw std::domain_error("Matrix is singular");
        if(pivot!=k) std::swap(pomocna.b[k],pomocna.b[pivot]);
        double faktor=pomocna[k][k];
        for(int j=0;j<2*n;j++){
            pomocna[k][j]/=faktor;
        }
        for(int i=0;i<n;i++){
            if(i!=k){
                faktor=pomocna[i][k];
                for(int j=0;j<2*n;j++){
                    pomocna[i][j]-=faktor*pomocna[k][j];
                }
            }
        }
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            b[i][j]=pomocna[i][n+j];
        }
    }
    }
friend Matrix Inverse(Matrix m){
        m.Invert();
        return m;
    }
void ReduceToRREF(){
     int red=0;
     int kolona=0;
     double eps=GetEpsilon();

     while(red<NRows() && kolona<NCols()){
        int pivot=red;
        for(int i=red+1;i<NRows();i++){
            if(std::abs(b[i][kolona])>std::abs(b[pivot][kolona]))
                pivot=i;
        }

        if(std::abs(b[pivot][kolona])<=eps){
            kolona++;
            continue;
        }

        if(pivot!=red){
            std::swap(b[red],b[pivot]);
        }

        double faktor=b[red][kolona];
        for(int j=0;j<NCols();j++)
            b[red][j]/=faktor;

        for(int i=0;i<NRows();i++){
            if(i!=red){
                faktor=b[i][kolona];
                for(int j=0;j<NCols();j++)
                    b[i][j]-=faktor*b[red][j];
            }
        }

        red++;
        kolona++;
      }

      Chop(eps);
    }
   
friend Matrix RREF(Matrix m){
        m.ReduceToRREF();
        return m;
    }
int Rank(){
       Matrix m(*this);
       m.ReduceToRREF();
       int rang=0;

       for(int i=0;i<m.NRows();i++){
           bool nenulti=false;
           for(int j=0;j<m.NCols();j++){
               if(std::abs(m[i][j])>=m.GetEpsilon()){
                   nenulti=true;
                   break;
                }
            }
        if(nenulti) rang++;
        }
        return rang;
    }
friend int Rank(Matrix m){
        return m.Rank();
    }

};
class LUDecomposer{
    Matrix LU;
    std::vector<int> p;
    double eps;

public:
LUDecomposer(Matrix m) : LU(m), p(m.NRows()), eps(m.GetEpsilon()) {
    if(m.NRows()!=m.NCols()) throw std::domain_error("Matrix is not square");
    int n=m.NRows();
    LU=m;
    eps=m.GetEpsilon();
    p.resize(n);
    for(int i=0;i<n;i++){
        p[i]=i;
    }
    for(int k=0;k<n;k++){
        int pivot=k;
        for(int i=k+1;i<n;i++){
            if(std::abs(LU[i][k])>std::abs(LU[pivot][k])) pivot=i;
        }
        if(std::abs(LU[pivot][k])<=eps) throw std::domain_error("Matrix is singular");
        if(pivot!=k){
        for(int j=0;j<n;j++){
         std::swap(LU[k][j],LU[pivot][j]);
        }
        std::swap(p[k],p[pivot]);
        }
        for(int i=k+1;i<n;i++){
            LU[i][k]/=LU[k][k];
            for(int j=k+1;j<n;j++)
                LU[i][j]-=LU[i][k]*LU[k][j];
        }
    }
}
Matrix GetCompactLU() const{
    return LU;
}
Matrix GetL() const{
    int n=LU.NRows();
    Matrix L(n,n);
    for(int i=0;i<n;i++){
        L[i][i]=1;
        for(int j=0;j<i;j++){
            L[i][j]=LU[i][j];
        }
    }
    return L;
}
Matrix GetU() const{
    int n=LU.NRows();
    Matrix U(n,n);
    for(int i=0;i<n;i++){
        for(int j=i;j<n;j++){
            U[i][j]=LU[i][j];
        }
    }
    return U;
}
Vector GetPermuation() const{
    int n=p.size();
    Vector v(n);

    for(int i=0;i<n;i++)
        v[i]=p[i]+1;

    return v;
}
void Solve(const Vector &b,Vector &x) const{
    int n=LU.NRows();
    if(b.NElems()!=n || x.NElems()!=n) throw std::domain_error("Incompatible formats");
    Vector kopija=b;
    Vector y(n);
    for(int i=0;i<n;i++){
        y[i]=kopija[p[i]];
        for(int j=0;j<i;j++)
            y[i]-=LU[i][j]*y[j];
    }
    for(int i=n-1;i>=0;i--){
        x[i]=y[i];
        for(int j=i+1;j<n;j++)
            x[i]-=LU[i][j]*x[j];
        x[i]/=LU[i][i];
    }
}
Vector Solve(Vector b) const {
    Vector x(b.NElems());
    Solve(b,x);
    return x;
}
void Solve(const Matrix &b,Matrix &x) const{
    int n=LU.NRows();
    if(b.NRows()!=n || x.NRows()!=n || x.NCols()!=b.NCols()) throw std::domain_error("Incompatible formats");
    for(int k=0;k<b.NCols();k++){
        Vector v(n),r(n);
        for(int i=0;i<n;i++){
            v[i]=b[i][k];
        }
        Solve(v,r);
        for(int i=0;i<n;i++){
            x[i][k]=r[i];
        }
    }
}
Matrix Solve(Matrix b) const{
    Matrix x(b.NRows(),b.NCols());
    Solve(b,x);
    return x;
}
};
class QRDecomposer{
    Matrix qr;
    Vector d;
    double eps;

public:
QRDecomposer(Matrix m) : qr(m), d(m.NCols()), eps(m.GetEpsilon())  {
    if(m.NRows()<m.NCols()) throw std::domain_error("Invalid matrix format");

    int n=m.NRows();
    int p=m.NCols();

    qr=m;
    d=Vector(p);
    eps=m.GetEpsilon();

    for(int k=0;k<p;k++){
        double norma=0;
        for(int i=k;i<n;i++){
            norma+=qr[i][k]*qr[i][k];
        }
        norma=std::sqrt(norma);
        if(norma<=eps) throw std::domain_error("Matrix is singular");

        if(qr[k][k]<0) norma=-norma;
        for(int i=k;i<n;i++){
            qr[i][k]/=norma;
        }
        qr[k][k]+=1;
        for(int j=k+1;j<p;j++){
            double suma=0;
            for(int i=k;i<n;i++){
                suma+=qr[i][k]*qr[i][j];
            }
            suma=-suma/qr[k][k];
            for(int i=k;i<n;i++){
                qr[i][j]+=suma*qr[i][k];
            }
        }
        d[k]=-norma;
    }
}
Vector MulQWith(Vector v) const{
    int n=qr.NRows();
    int p=qr.NCols();
    if(v.NElems()!=n) throw std::domain_error("Incompatible formats");
    for(int k=p-1;k>=0;k--){
        double suma=0;
        for(int i=k;i<n;i++)
            suma+=qr[i][k]*v[i];
        suma=-suma/qr[k][k];
        for(int i=k;i<n;i++)
            v[i]+=suma*qr[i][k];
    }
    return v;
}
Vector MulQTWith(Vector v) const{
    int n=qr.NRows();
    int p=qr.NCols();
    if(v.NElems()!=n) throw std::domain_error("Incompatible formats");
    for(int k=0;k<p;k++){
        double suma=0;
        for(int i=k;i<n;i++)
            suma+=qr[i][k]*v[i];
        suma=-suma/qr[k][k];
        for(int i=k;i<n;i++)
            v[i]+=suma*qr[i][k];
    }
    return v;
}

Matrix MulQWith(Matrix m) const{
    int n=qr.NRows();
    if(m.NRows()!=n) throw std::domain_error("Incompatible formats");

    Matrix rezultat(n,m.NCols());

    for(int j=0;j<m.NCols();j++){
        Vector v(n);

        for(int i=0;i<n;i++){
            v[i]=m[i][j];
        }
        v=MulQWith(v);
        for(int i=0;i<n;i++){
            rezultat[i][j]=v[i];
        }
    }
    return rezultat;
}
Matrix MulQTWith(Matrix m) const{
    int n=qr.NRows();
    if(m.NRows()!=n) throw std::domain_error("Incompatible formats");
    Matrix rezultat(n,m.NCols());
    for(int j=0;j<m.NCols();j++){
        Vector v(n);
        for(int i=0;i<n;i++){
            v[i]=m[i][j];
        }
        v=MulQTWith(v);
        for(int i=0;i<n;i++){
            rezultat[i][j]=v[i];
        }
    }
    return rezultat;
}
Matrix GetR() const{
    int n=qr.NRows();
    int p=qr.NCols();
    Matrix R(n,p);
    for(int i=0;i<p;i++){
        R[i][i]=d[i];
        for(int j=i+1;j<p;j++){
            R[i][j]=qr[i][j];
        }
    }
    return R;
}
Matrix GetQ() const{
    int n=qr.NRows();
    Matrix Q(n,n);
    for(int j=0;j<n;j++){
        Vector v(n);
        v[j]=1;
        v=MulQWith(v);
        for(int i=0;i<n;i++){
            Q[i][j]=v[i];
        }
    }
    return Q;
}
void Solve(const Vector &b,Vector &x) const{
    int n=qr.NRows();
    if(qr.NRows()!=qr.NCols()) throw std::domain_error("Matrix is not square");
    if(b.NElems()!=n || x.NElems()!=n) throw std::domain_error("Incompatible formats");
    Vector y=MulQTWith(b);
    for(int i=n-1;i>=0;i--){
        x[i]=y[i];
        for(int j=i+1;j<n;j++)
            x[i]-=qr[i][j]*x[j];
        x[i]/=d[i];
    }
}

Vector Solve(Vector b) const{
    Vector x(b.NElems());
    Solve(b,x);
    return x;
}

void Solve(const Matrix &b,Matrix &x) const{
    int n=qr.NRows();
    if(qr.NRows()!=qr.NCols()) throw std::domain_error("Matrix is not square");
    if(b.NRows()!=n || x.NRows()!=n || x.NCols()!=b.NCols()) throw std::domain_error("Incompatible formats");
    Matrix kopija=b;
    for(int j=0;j<kopija.NCols();j++){
        Vector v(n),r(n);
        for(int i=0;i<n;i++)
            v[i]=kopija[i][j];
        Solve(v,r);
        for(int i=0;i<n;i++)
            x[i][j]=r[i];
    }
}

Matrix Solve(Matrix b) const{
    Matrix x(b.NRows(),b.NCols());
    Solve(b,x);
    return x;
}

};





int main() {
    
    
    return 0;
}
