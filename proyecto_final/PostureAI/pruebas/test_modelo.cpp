#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <vector>
#include <array>
#include <iomanip>
#include "../firmware/PostureAI/modelo_int8.h"
int main(int argc,char**argv){std::ifstream f(argc>1?argv[1]:"datos/test_vectores.csv");if(!f)return 2;std::string l;getline(f,l);std::vector<std::array<float,3>> a;int n=0,ok=0,match=0;while(getline(f,l)){std::stringstream s(l);std::string z;std::array<float,3>x;for(auto&v:x){getline(s,z,',');v=std::stof(z);}getline(s,z,',');int y=std::stoi(z);getline(s,z,',');int p=std::stoi(z);int k=infer(x.data());ok+=k==y;match+=k==p;n++;a.push_back(x);}if(n==0)return 3;volatile int sink=0;auto start=std::chrono::steady_clock::now();for(int i=0;i<2000;i++)for(auto&x:a)sink+=infer(x.data());auto end=std::chrono::steady_clock::now();double us=std::chrono::duration<double,std::micro>(end-start).count()/(2000*n);std::cout<<"N="<<n<<"\nCorrectas="<<ok<<"\nCoincidencia Python-C++="<<match<<"\nLatencia media host (us/inferencia)="<<std::fixed<<std::setprecision(6)<<us<<"\nBytes parametros="<<sizeof(W)+sizeof(B)<<"\nChecksum="<<sink<<"\n";return match==n?0:1;}
