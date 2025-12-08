#include <stdio.h>

typedef unsigned int nat;
nat n;
float x;
float y;
float im;
float f(float x){
    
    return (x*x*x);
};


int main()
{
    
    x = 0;
    printf("f(x) = x^3 :\n");
    for (int i = 0; i <= 6; i++){
        float im = f(x+i);
        printf("f(%f) = %f\n",x+i,im);
    };
    return im;
}