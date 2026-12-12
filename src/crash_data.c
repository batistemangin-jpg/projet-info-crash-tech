#include <stdio.h>
#include <stdlib.h>
#include <crash_data.h>


int max2(int a, int b){
    if( a > b){
        return a;
    }
    return b;
}

int min2(int a, int b){
    if( a < b){
        return a;
    }
    return b;
}

int min3(int a, int b , int c){
    if(min2(a,b) < c){
        return min2(a,b);
    }
        return c;
}

int max3(int a, int b, int c){
     if(max2(a,b) > c){
        return min2(a,b);
    }
    return c;
}


pArbre