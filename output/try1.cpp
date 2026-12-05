/* out5 */
#ifndef rop_out5
#define rop_out5

/* inline_rt */
#undef inline_rt
#if defined(__STDC_HOSTED__) && __STDC_HOSTED__
    #if defined(_MSC_VER)
        #define inline_rt __forceinline
    #elif defined(__GNUC__) || defined(__clang__)
        #define inline_rt __attribute__((always_inline)) inline
    #elif defined(__INTEL_COMPILER) || defined(__ICC)
        #define inline_rt __forceinline
    #elif defined(__DMC__) || defined(_DIGITAL_MARS)
        #define inline_rt __inline
    #else
        #define inline_rt inline
    #endif
#else
    #define inline_rt inline
#endif

#define always_write_rt 0



/* output */
#include<rth_io>

namespace{
    constexpr char hexlist[]={'0','1','2','3','4','5','6','7','8','9','a','b','c','d','e','f'};
namespace rangtt{
    struct stdout_rt{
        bool iserr=false;
        inline_rt decltype(sizeof(0)) put(char c){
            #if always_write_rt==0
                if(iserr)return 0;
                int a=writer(&c,1);
                if(a==-1){iserr=true;return 0;}
            #else
                writer(&c,1);
            #endif
            return 1;
        }
        inline_rt decltype(sizeof(0)) write(const char* b,decltype(sizeof(0)) l){
            #if always_write_rt==0
                if(iserr)return 0;
                int a=writer(b,l);
                if(a==-1){iserr=true;return 0;}
            #else
                writer(b,l);
            #endif
            return l;
        }
        inline_rt decltype(sizeof(0)) puts(const char* b){
            #if always_write_rt==0
                if(iserr)return 0;
            #endif
            decltype(sizeof(0)) l=0;
            while(*(b+l))l++;
            #if always_write_rt==0
                int a=writer(b,l);
                if(a==-1){iserr=true;return 0;}
            #else
                writer(b,l);
            #endif
            return l;
        }
    };
    inline_rt char* lltoa(long long val, char* buf){
            char* p=buf+20;
            *p=0;
            unsigned long long u;
            if(val<0){
                u = (unsigned long long)(-val);
                do{
                    unsigned long long rem = u % 10;
                    *--p='0' | (char)rem;
                    u /= 10;
                }while(u);
                *--p='-';
            }
            else{
                u=(unsigned long long)val;
                do{
                    unsigned long long rem = u%10;
                    *--p='0' | (char)rem;
                    u/=10;
                }while (u);
            }
            return p;
        }
    inline_rt char* ulltoa(unsigned long long val, char* buf){
            char* p=buf+20;
            *p=0;
            do{
                unsigned long long rem = val % 10;
                *--p='0' | (char)rem;
                val/=10;
            }while(val);
            return p;
        }
    stdout_rt outrt{};
    inline_rt stdout_rt& operator<<(stdout_rt& a,bool b){
        if(b) a.put('1');
        a.put('0');
        return a;
    }
    inline_rt stdout_rt& operator<<(stdout_rt& a,char b){
        a.put(b);
        return a;
    }
    inline_rt stdout_rt& operator<<(stdout_rt& a,signed char b){
        a.put(b);
        return a;
    }
    inline_rt stdout_rt& operator<<(stdout_rt& a,unsigned char b){
        a.put(b);
        return a;
    }
    inline_rt stdout_rt& operator<<(stdout_rt& a,short b){
        char c[21]={};
        char* p=lltoa((long long)b,c);
        decltype(sizeof(0)) l=(c+20)-p;
        a.write(p,l);
        return a;
    }
    inline_rt stdout_rt& operator<<(stdout_rt& a,int b){
        char c[21]={};
        char* p=lltoa((long long)b,c);
        decltype(sizeof(0)) l=(c+20)-p;
        a.write(p,l);
        return a;
    }
    inline_rt stdout_rt& operator<<(stdout_rt& a,long b){
        char c[21]={};
        char* p=lltoa((long long)b,c);
        decltype(sizeof(0)) l=(c+20)-p;
        a.write(p,l);
        return a;
    }
    inline_rt stdout_rt& operator<<(stdout_rt& a,long long b){
        char c[21]={};
        char* p=lltoa(b,c);
        decltype(sizeof(0)) l=(c+20)-p;
        a.write(p,l);
        return a;
    }
    inline_rt stdout_rt& operator<<(stdout_rt& a,unsigned short b){
        char c[21]={};
        char* p=ulltoa((unsigned long long)b,c);
        decltype(sizeof(0)) l=(c+20)-p;
        a.write(p,l);
        return a;
    }
    inline_rt stdout_rt& operator<<(stdout_rt& a,unsigned b){
        char c[21]={};
        char* p=ulltoa((unsigned long long)b,c);
        decltype(sizeof(0)) l=(c+20)-p;
        a.write(p,l);
        return a;
    }
    inline_rt stdout_rt& operator<<(stdout_rt& a,unsigned long b){
        char c[21]={};
        char* p=ulltoa((unsigned long long)b,c);
        decltype(sizeof(0)) l=(c+20)-p;
        a.write(p,l);
        return a;
    }
    inline_rt stdout_rt& operator<<(stdout_rt& a,unsigned long long b){
        char c[21]={};
        char* p=ulltoa(b,c);
        decltype(sizeof(0)) l=(c+20)-p;
        a.write(p,l);
        return a;
    }
    inline_rt stdout_rt& operator<<(stdout_rt& a,void* b){
        char c[(sizeof(void*)<<1)+2]={};
        c[0]='0';
        c[1]='x';
        unsigned long long ax=(unsigned long long)b;
        for(int i=0;i<(sizeof(void*)<<1);i++){
            int shift=((sizeof(void*)<<1)-1-i) <<2;
            c[2+i]=hexlist[(ax>>shift)&0xF];
        }
        a.write(c,(sizeof(void*)<<1)+2);
        return a;
    }
    inline_rt stdout_rt& operator<<(stdout_rt& a,const char* b){
        decltype(sizeof(0)) l=0;
        while(*(b+l))l++;
        a.write(b,l);
        return a;
    }
    inline_rt stdout_rt& operator<<(stdout_rt& a,char* b){
        decltype(sizeof(0)) l=0;
        while(*(b+l))l++;
        a.write(b,l);
        return a;
    }
    template<typename T>
    inline_rt stdout_rt& operator<<(stdout_rt& a,T b){
        int c=static_cast<int>(b);
        return a<<c;
    }
    template<typename T>
    inline_rt stdout_rt& operator<<(stdout_rt& a,T* b){
        return a<<((void*)b);
    }

}
}
#endif
/*
 ____      _    _   _  ____ _____ _____ 
|  _ \    / \  | \ | |/ ___|_   _|_   _|
| |_) |  / _ \ |  \| | |  _  | |   | |  
|  _ <  / ___ \| |\  | |_| | | |   | |  
|_| \_\/_/   \_\_| \_|\____| |_|   |_|  

*/
