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
    static const char bin_lut[16][5]={
        "0000","0001","0010","0011",
        "0100","0101","0110","0111",
        "1000","1001","1010","1011",
        "1100","1101","1110","1111"
    };
    template<typename T>
    char* bin(T a, char* buf){
        const unsigned char* b = (const unsigned char*)&a;
        char* p = buf;
        for (int i = (int)sizeof(T) - 1; i >= 0; --i) {
            const char* hi = bin_lut[b[i] >> 4];
            const char* lo = bin_lut[b[i] & 0xF];
            p[0] = hi[0]; p[1] = hi[1]; p[2] = hi[2]; p[3] = hi[3];
            p[4] = lo[0]; p[5] = lo[1]; p[6] = lo[2]; p[7] = lo[3];
            p += 8;
        }
        *p = '\0';
        return buf;
    }
    struct stdout_rt{
        bool iserr=false;
        int boolstr=0;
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
                long a=writer(b,l);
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
        inline_rt stdout_rt& boolstrf(bool a){
            boolstr=a;
            return *this;
        }
        inline_rt stdout_rt& clear(){
            iserr=false;
            boolstr=0;
            return *this;
        }
        inline_rt bool bad(){
            return iserr;
        }
        template<typename T>
        inline_rt stdout_rt& bin(T a){
            char b[65]={};
            rangtt::bin(a,(char*)b);
            #if always_write_rt==0
                if(iserr)return *this;
                long v=writer((char*)b,64);
                if(v==-1){iserr=true;return *this;}
            #else
                writer(b,64);
            #endif
            return *this;
        }
        template<typename T>
        inline_rt stdout_rt& bin(T a, decltype(sizeof(0)) c){
            char b[8 * sizeof(T) + 1] = {};
            rangtt::bin(a, b);
            decltype(sizeof(0)) nbits = sizeof(T)<<3;

            if (c > nbits) c = nbits;                        
            if (c == 0) return *this;

            const char* p = b + (nbits - c);
            #if always_write_rt == 0
                if (iserr) return *this;
                long v = writer(p, c);
                if (v != (long)c) { iserr = true; return *this; }
            #else
                writer(p, c);
            #endif
            return *this;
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
    
    #ifndef FLOATSTR_H
    #define FLOATSTR_H

    /* Shortest round-trip decimal.  Notation follows printf("%.*g", digits, x):
    fixed when -4 <= e10 < digits, otherwise scientific.  Buffer >= 64 bytes. */

    #if defined(__cplusplus) && (__cplusplus >= 201103L)
    static thread_local int ftoa_kind=53;
    static thread_local long double ftoa_ldval;
    #elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
    static _Thread_local int ftoa_kind=53;
    static _Thread_local long double ftoa_ldval;
    #else
    static int ftoa_kind=53;
    static long double ftoa_ldval;
    #endif
    #if defined(__cplusplus) && (__cplusplus >= 201103L)
    static thread_local unsigned ftoa_A[1400];
    static thread_local char ftoa_XD[12000],ftoa_HD[12000],ftoa_LD[12000],ftoa_CD[40],ftoa_CC[40];
    #elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
    static _Thread_local unsigned ftoa_A[1400];
    static _Thread_local char ftoa_XD[12000],ftoa_HD[12000],ftoa_LD[12000],ftoa_CD[40],ftoa_CC[40];
    #else
    static unsigned ftoa_A[1400];
    static char ftoa_XD[12000],ftoa_HD[12000],ftoa_LD[12000],ftoa_CD[40],ftoa_CC[40];
    #endif

    static inline char *ftoa(char *c,double a)
    {
        unsigned m[4];char ed[8];
        int ml=1,e=0,p=53,ef=0,pw=0,neg=0,mode=ftoa_kind,sp=0,i,j,le;
        unsigned short z=1;le=*(unsigned char*)&z;
        ftoa_kind=53;
        if(mode==24){
            float fv=(float)a;unsigned char *q=(unsigned char*)&fv;unsigned long long u=0,v;
            if(le)for(i=0;i<4;i++)u|=(unsigned long long)q[i]<<(8*i);
            else for(i=0;i<4;i++)u=(u<<8)|q[i];
            neg=(int)(u>>31);ef=(int)((u>>23)&255);v=u&0x7fffffULL;
            if(ef==255)sp=v?2:1;
            else if(ef==0&&v==0)sp=3;
            else{
                p=24;
                if(ef==0){e=-149;pw=0;}else{v|=(1ULL<<23);e=ef-150;pw=(v==(1ULL<<23));}
                if(v){ml=0;while(v){m[ml++]=(unsigned)(v%1000000000u);v/=1000000000u;}}
                else{m[0]=0;ml=1;}
            }
        }else if(mode==64||mode==113){
            long double lv=ftoa_ldval;unsigned char *q=(unsigned char*)&lv;
            if(mode==113){
                unsigned long long nz=0;
                if(le){ef=q[14]|((q[15]&0x7f)<<8);neg=q[15]>>7;for(i=0;i<14;i++)nz|=q[i];}
                else{ef=q[1]|((q[0]&0x7f)<<8);neg=q[0]>>7;for(i=2;i<16;i++)nz|=q[i];}
                if(ef==32767)sp=nz?2:1;
                else if(ef==0&&nz==0)sp=3;
                else{
                    p=113;ml=1;m[0]=ef?1:0;pw=(ef&&nz==0);
                    for(i=111;i>=0;i--){
                        unsigned long long t,carry;
                        int bit;
                        if(le)bit=(q[i>>3]>>(i&7))&1;
                        else bit=(q[15-(i>>3)]>>(i&7))&1;
                        carry=0;
                        for(j=0;j<ml;j++){t=(unsigned long long)m[j]*2+carry;m[j]=(unsigned)(t%1000000000u);carry=t/1000000000u;}
                        if(carry)m[ml++]=(unsigned)carry;
                        carry=(unsigned)bit;j=0;
                        while(carry){if(j==ml)m[ml++]=0;t=(unsigned long long)m[j]+carry;m[j]=(unsigned)(t%1000000000u);carry=t/1000000000u;j++;}
                    }
                    e=ef?ef-16495:-16494;
                }
            }else{
                unsigned long long nz=0;
                if(le){ef=q[8]|((q[9]&0x7f)<<8);neg=q[9]>>7;for(i=0;i<7;i++)nz|=q[i];nz|=(q[7]&0x7f);}
                else{ef=q[1]|((q[0]&0x7f)<<8);neg=q[0]>>7;for(i=2;i<9;i++)nz|=q[i];nz|=(q[9]&0x7f);}
                if(ef==32767)sp=nz?2:1;
                else if(ef==0&&nz==0)sp=3;
                else{
                    p=64;ml=1;m[0]=ef?1:0;pw=(ef&&nz==0);
                    for(i=62;i>=0;i--){
                        unsigned long long t,carry;
                        int bit;
                        if(le)bit=(q[i>>3]>>(i&7))&1;
                        else bit=(q[9-(i>>3)]>>(i&7))&1;
                        carry=0;
                        for(j=0;j<ml;j++){t=(unsigned long long)m[j]*2+carry;m[j]=(unsigned)(t%1000000000u);carry=t/1000000000u;}
                        if(carry)m[ml++]=(unsigned)carry;
                        carry=(unsigned)bit;j=0;
                        while(carry){if(j==ml)m[ml++]=0;t=(unsigned long long)m[j]+carry;m[j]=(unsigned)(t%1000000000u);carry=t/1000000000u;j++;}
                    }
                    e=ef?ef-16446:-16445;
                }
            }
        }else{
            unsigned char *q=(unsigned char*)&a;unsigned long long u=0,v;
            if(le)for(i=0;i<8;i++)u|=(unsigned long long)q[i]<<(8*i);
            else for(i=0;i<8;i++)u=(u<<8)|q[i];
            neg=(int)(u>>63);ef=(int)((u>>52)&2047);v=u&((1ULL<<52)-1);
            if(ef==2047)sp=v?2:1;
            else if(ef==0&&v==0)sp=3;
            else{
                if(ef==0){e=-1074;pw=0;}else{v|=(1ULL<<52);e=ef-1075;pw=(v==(1ULL<<52));}
                if(v){ml=0;while(v){m[ml++]=(unsigned)(v%1000000000u);v/=1000000000u;}}
                else{m[0]=0;ml=1;}
            }
        }
        if(sp){
            const char *s=sp==1?"inf":(sp==2?"nan":"0");char *o=c;
            if(neg)*o++='-';while(*s)*o++=*s++;*o=0;return c;
        }
        if(mode==24||mode==53){
            double av=mode==24?(double)(float)a:a;
            if(av<0)av=-av;
            if(av>0.0&&av<1.8446744073709550e19){
                double pp=1.0;int kk;
                for(kk=0;kk<=12;kk++){
                    double ss=av*pp;
                    if(ss<1.8446744073709550e19){
                        unsigned long long D0=(unsigned long long)(ss+0.5);
                        if(D0<9007199254740992ULL){
                            int have=0,amb=0,delta;unsigned long long best=0;
                            for(delta=-2;delta<=2;delta++){
                                long long DD=(long long)D0+delta;
                                if(DD<0||DD>=9007199254740992LL)continue;
                                {double bk=(double)DD/pp;
                                int mt=(mode==24?((float)bk==(float)av):(bk==av));
                                if(mt&&mode==24){
                                    float fv=(float)av;
                                    if(bk!=(double)fv){
                                        unsigned char *fp=(unsigned char*)&fv;unsigned uu=0,un;int ii;
                                        if(le)for(ii=0;ii<4;ii++)uu|=(unsigned)fp[ii]<<(8*ii);
                                        else for(ii=0;ii<4;ii++)uu=(uu<<8)|fp[ii];
                                        un=bk>(double)fv?uu+1:uu-1;
                                        {float nv;unsigned char *np=(unsigned char*)&nv;
                                        if(le)for(ii=0;ii<4;ii++)np[ii]=(unsigned char)(un>>(8*ii));
                                        else for(ii=0;ii<4;ii++)np[ii]=(unsigned char)(un>>(8*(3-ii)));
                                        if(bk==((double)fv+(double)nv)*0.5)mt=0;}
                                    }
                                }
                                if(mt){if(have)amb=1;else{have=1;best=(unsigned long long)DD;}}
                                }}
                            if(amb)break;
                            if(have){
                                char fc[40],tmp[24];int n2=0,dn2=0,q2=-kk,e102;unsigned long long t2=best;char *o2;
                                while(t2){tmp[n2++]=(char)('0'+t2%10);t2/=10;}
                                while(n2)fc[dn2++]=tmp[--n2];
                                while(dn2>1&&fc[dn2-1]=='0'){dn2--;q2++;}
                                e102=q2+dn2-1;o2=c;if(neg)*o2++='-';
                                if(e102<-4||e102>=dn2){
                                    *o2++=fc[0];
                                    if(dn2>1){*o2++='.';for(kk=1;kk<dn2;kk++)*o2++=fc[kk];}
                                    *o2++='e';if(e102<0){*o2++='-';e102=-e102;}else *o2++='+';
                                    n2=0;do{tmp[n2++]=(char)('0'+e102%10);e102/=10;}while(e102);
                                    while(n2<2)tmp[n2++]='0';
                                    while(n2)*o2++=tmp[--n2];
                                }else if(e102>=0){
                                    int id2=e102+1;
                                    if(dn2<=id2){for(kk=0;kk<dn2;kk++)*o2++=fc[kk];for(kk=dn2;kk<id2;kk++)*o2++='0';}
                                    else{for(kk=0;kk<id2;kk++)*o2++=fc[kk];*o2++='.';for(kk=id2;kk<dn2;kk++)*o2++=fc[kk];}
                                }else{
                                    *o2++='0';*o2++='.';
                                    for(kk=0;kk<-e102-1;kk++)*o2++='0';
                                    for(kk=0;kk<dn2;kk++)*o2++=fc[kk];
                                }
                                *o2=0;return c;
                            }
                        }else break;
                    }
                    pp*=10.0;
                }
            }
        }
        {
            int site,shift,five,sc,nn,pos,top,div,bi,ci,lx=0,kx=0,hl=0,hs=0,ll=0,ls=0;
            int maxd,dn=0,q=0,fok=0,cok=0,up=0,e10,intd,ec,cn=0,even=(m[0]&1u)==0;
            unsigned long long carry,tt;
            char *dbuf,*o;
            for(site=0;site<3;site++){
                if(site==0){
                    for(i=0;i<ml;i++)ftoa_A[i]=m[i];nn=ml;shift=e;five=e<0;if(five)shift=-e;
                }else if(site==1){
                    for(i=0;i<ml;i++)ftoa_A[i]=m[i];nn=ml;
                    carry=0;for(i=0;i<nn;i++){tt=(unsigned long long)ftoa_A[i]*2+carry;ftoa_A[i]=(unsigned)(tt%1000000000u);carry=tt/1000000000u;}
                    while(carry){ftoa_A[nn++]=(unsigned)(carry%1000000000u);carry/=1000000000u;}
                    carry=1;i=0;while(carry){if(i==nn)ftoa_A[nn++]=0;tt=(unsigned long long)ftoa_A[i]+carry;ftoa_A[i]=(unsigned)(tt%1000000000u);carry=tt/1000000000u;i++;}
                    shift=e-1;five=shift<0;if(five)shift=-shift;
                }else{
                    unsigned mul=(pw&&ef>1)?4u:2u;
                    for(i=0;i<ml;i++)ftoa_A[i]=m[i];nn=ml;
                    carry=0;for(i=0;i<nn;i++){tt=(unsigned long long)ftoa_A[i]*mul+carry;ftoa_A[i]=(unsigned)(tt%1000000000u);carry=tt/1000000000u;}
                    while(carry){ftoa_A[nn++]=(unsigned)(carry%1000000000u);carry/=1000000000u;}
                    carry=1;i=0;while(carry){if(ftoa_A[i]>=carry){ftoa_A[i]-=(unsigned)carry;carry=0;}else{ftoa_A[i]=(unsigned)((unsigned long long)ftoa_A[i]+1000000000u-carry);carry=1;}i++;}
                    while(nn>1&&ftoa_A[nn-1]==0)nn--;
                    shift=(pw&&ef>1)?e-2:e-1;five=shift<0;if(five)shift=-shift;
                }
                while(shift>0){
                    unsigned mul;int step,kk;
                    if(five){
                        if(shift>=12){mul=244140625u;step=12;}
                        else{unsigned pp=1;kk=shift;while(kk--)pp*=5u;mul=pp;step=shift;}
                    }else{
                        if(shift>=29){mul=536870912u;step=29;}
                        else{mul=1u<<shift;step=shift;}
                    }
                    carry=0;
                    for(i=0;i<nn;i++){tt=(unsigned long long)ftoa_A[i]*mul+carry;ftoa_A[i]=(unsigned)(tt%1000000000u);carry=tt/1000000000u;}
                    while(carry){ftoa_A[nn++]=(unsigned)(carry%1000000000u);carry/=1000000000u;}
                    shift-=step;
                }
                i=nn-1;while(i>0&&ftoa_A[i]==0)i--;
                pos=0;top=ftoa_A[i];div=1;while(top>=10){top/=10;div*=10;}
                dbuf=site==0?ftoa_XD:(site==1?ftoa_HD:ftoa_LD);
                while(div){dbuf[pos++]=(char)('0'+(ftoa_A[i]/div)%10);div/=10;}
                for(i--;i>=0;i--){div=100000000u;while(div){dbuf[pos++]=(char)('0'+(ftoa_A[i]/div)%10);div/=10;}}
                if(site==0){lx=pos;sc=e<0?-e:0;kx=pos-sc;}
                else if(site==1){hl=pos;hs=e-1<0?1-e:0;}
                else{ll=pos;sc=(pw&&ef>1)?e-2:e-1;ls=sc<0?-sc:0;}
            }
            maxd=p<=24?9:(p<=53?17:(p<=64?21:36));
            for(j=1;j<=maxd;j++){
                for(i=0;i<j;i++)ftoa_CD[i]=(i<lx)?ftoa_XD[i]:'0';
                q=kx-j;cok=0;
                for(ci=0;ci<2;ci++){
                    int cdn,ok=1,extra=0;
                    const char *cp;
                    if(ci==0){cp=ftoa_CD;cdn=j;}
                    else{
                        if(j>=lx)break;
                        for(i=0;i<j;i++)ftoa_CC[i]=ftoa_CD[i];
                        i=j-1;while(i>=0&&ftoa_CC[i]=='9'){ftoa_CC[i]='0';i--;}
                        if(i>=0)ftoa_CC[i]++;
                        else{extra=1;for(i=j;i>0;i--)ftoa_CC[i]=ftoa_CC[i-1];ftoa_CC[0]='1';}
                        cp=ftoa_CC;cdn=j+extra;
                    }
                    for(bi=0;bi<2;bi++){
                        const char *bd=bi?ftoa_HD:ftoa_LD;
                        int bn=bi?hl:ll,bs=bi?hs:ls;
                        int p1=cdn-1+q,p2=bn-1-bs,lo=q<-bs?q:-bs,posi,cmp=0;
                        if(p1!=p2)cmp=p1>p2?1:-1;
                        else for(posi=p1;posi>=lo;posi--){
                            int i1=cdn-1-(posi-q),i2=bn-1-(posi+bs);
                            int c1=(i1>=0&&i1<cdn)?cp[i1]-'0':0;
                            int c2=(i2>=0&&i2<bn)?bd[i2]-'0':0;
                            if(c1!=c2){cmp=c1>c2?1:-1;break;}
                        }
                        if(bi==0){if(even?cmp<0:cmp<=0)ok=0;}
                        else{if(even?cmp>0:cmp>=0)ok=0;}
                    }
                    if(ci==0)fok=ok;else{cok=ok;cn=cdn;}
                }
                if(fok||cok){
                    up=0;
                    if(j<lx){
                        int dg=ftoa_XD[j]-'0';
                        if(dg>5)up=1;
                        else if(dg==5){
                            int nz=0;
                            for(i=j+1;i<lx;i++)if(ftoa_XD[i]!='0'){nz=1;break;}
                            up=nz?1:((ftoa_XD[j-1]-'0')&1);
                        }
                    }
                    if(fok&&(!cok||!up)){dn=j;q=kx-j;break;}
                    dn=cn;q=kx-j;
                    for(i=0;i<cn;i++)ftoa_CD[i]=ftoa_CC[i];
                    break;
                }
            }
            if(!dn){dn=maxd;q=kx-maxd;for(i=0;i<dn;i++)ftoa_CD[i]=(i<lx)?ftoa_XD[i]:'0';}
            while(dn>1&&ftoa_CD[dn-1]=='0'){dn--;q++;}
            e10=q+dn-1;o=c;if(neg)*o++='-';
            if(e10<-4||e10>=dn){
                *o++=ftoa_CD[0];
                if(dn>1){*o++='.';for(i=1;i<dn;i++)*o++=ftoa_CD[i];}
                *o++='e';if(e10<0){*o++='-';e10=-e10;}else *o++='+';
                ec=0;do{ed[ec++]=(char)('0'+e10%10);e10/=10;}while(e10);
                while(ec<2)ed[ec++]='0';
                while(ec)*o++=ed[--ec];
            }else if(e10>=0){
                intd=e10+1;
                if(dn<=intd){for(i=0;i<dn;i++)*o++=ftoa_CD[i];for(i=dn;i<intd;i++)*o++='0';}
                else{for(i=0;i<intd;i++)*o++=ftoa_CD[i];*o++='.';for(i=intd;i<dn;i++)*o++=ftoa_CD[i];}
            }else{
                *o++='0';*o++='.';
                for(i=0;i<-e10-1;i++)*o++='0';
                for(i=0;i<dn;i++)*o++=ftoa_CD[i];
            }
            *o=0;
        }
        return c;
    }
    #ifdef __cplusplus
    static inline char *ftoa(char *c,float a){ftoa_kind=24;return ftoa(c,(double)a);}
    static inline char *ftoa(char *c,long double a){
    #if defined(__LDBL_MANT_DIG__) && (__LDBL_MANT_DIG__ <= 53)
        return ftoa(c,(double)a);
    #elif defined(__LDBL_MANT_DIG__) && (__LDBL_MANT_DIG__ != 64) && (__LDBL_MANT_DIG__ != 113)
        return ftoa(c,(double)a);
    #else
        if(sizeof(a)==8){ftoa_kind=53;return ftoa(c,(double)a);}
        ftoa_ldval=a;
    #if defined(__LDBL_MANT_DIG__) && (__LDBL_MANT_DIG__ >= 113)
        ftoa_kind=113;
    #else
        ftoa_kind=64;
    #endif
        return ftoa(c,0.0);
    #endif
    }
    #endif
    #endif

    stdout_rt outrt{};
    inline_rt stdout_rt& operator<<(stdout_rt& a,bool b){
        switch(a.boolstr<<1+b){
            case 0:a.put('0');         break;
            case 1:a.put('1');         break;
            case 2:a.write("false",5); break;
            case 3:a.write("true",4);  break;
        }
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
    inline_rt stdout_rt& operator<<(stdout_rt& a,float b){
        char buf[64]={};
        ftoa(buf,b);
        a.puts(buf);
        return a;
    }
    inline_rt stdout_rt& operator<<(stdout_rt& a,double b){
        char buf[64]={};
        ftoa(buf,b);
        a.puts(buf);
        return a;
    }
    inline_rt stdout_rt& operator<<(stdout_rt& a,long double b){
        char buf[64]={};
        ftoa(buf,b);
        a.puts(buf);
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
