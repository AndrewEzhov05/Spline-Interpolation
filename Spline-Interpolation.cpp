#include <iostream>
using namespace std;
 
int main() {
  int n;
  cin >> n;
  double* x = new double [n + 1];
  double* y = new double [n + 1];
  for (int i = 0; i < n + 1; i++) {
    cin >> x[i] >> y[i];
  }
  double* h = new double [n + 1];
  double* f = new double [n + 1];
  for (int i = 1; i <= n; i++) {
    h[i] = x[i] - x[i - 1];
    f[i] = (y[i] - y[i - 1]) / h[i];
  }
  double* delta = new double [n + 1];
  double* lambda = new double [n + 1];
  delta[1] = - h[2]/(2*(h[1]+h[2]));
  lambda[1] = 1.5*(f[2] - f[1])/(h[1]+h[2]);
  for(int i=3; i<=n; i++){
    delta[i-1] = - h[i]/(2*h[i-1] + 2*h[i] + h[i-1]*delta[i-2]);
    lambda[i-1] = (3*f[i] - 3*f[i-1] - h[i-1]*lambda[i-2]) /
          (2*h[i-1] + 2*h[i] + h[i-1]*delta[i-2]);
  }
  double* c = new double [n + 1];
  double* b = new double [n + 1];
  double* d = new double [n + 1];
  c[0] = 0;
  c[n] = 0;
  for(int i=n; i>=2; i--){
      c[i-1] = delta[i-1]*c[i] + lambda[i-1];
   }
   for(int i=1; i<=n; i++){
      d[i] = (c[i] - c[i-1])/(3*h[i]);
      b[i] = f[i] + (2*c[i]*h[i] + h[i]*c[i-1])/3;
   }
  for (int i = 1; i <= n; i++) {
    cout << y[i] << '\t' << b[i] << '\t' << 
    c[i] << '\t' << d[i] << endl;
  }
  delete [] x;
  delete [] y;
  delete [] h;
  delete [] f;
  delete [] delta;
  delete [] lambda;
  delete [] c;
  delete [] b;
  delete [] d;
  return 0;
}