int abs(int);
int isdigit(int);
int atoi(const char *str);
double atof(const char * s);
long atol(const char *str);
double strtod (const char *nptr, char **endptr);
long int strtol(const char *nptr, char **endptr, int base);
unsigned long int strtoul(const char *nptr, char **endptr, int base);
int isalpha(int ch);
int isupper(int ch);
int rand(void);
void *bsearch(const void *key,const void *base0,unsigned nmemb,unsigned size);
long labs(long l);
void srand(unsigned x);
typedef struct {
	int	rem;	/* remainder ”µ*/		
	int	quot;	/* quotient */ 
} div_t;
div_t  div(int num, int denom);

typedef struct {
	long rem;	/* remainder ”µ*/		
	long quot;	/* quotient */ 
} ldiv_t;
ldiv_t ldiv(long num, long denom);
unsigned long _lrotl(unsigned long lvalue, int count);
unsigned long _lrotr(unsigned long rvalue, int count);
unsigned _rotl(unsigned lvalue,int count);
unsigned _rotr(unsigned rvalue,int count);
//void swap(char *p1, char *p2, unsigned width);
//void qsort(char *base, unsigned nel, unsigned width);
//int linsert(char*base,unsigned nel,unsigned width);
int compare(const void *p, const void *q);
//char* median(char *num,char *b,char *c);
void qsort(char *a,int n,int width);


