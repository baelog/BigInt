#ifndef BIGINT
#define BIGINT

#define MAX_BIGINT_SIZE 40
#define BASE 0xFF
#define BASE_LENGHT 8

#include <iostream>

class BigInt {
public:
    BigInt(unsigned char *nb, int size);
    BigInt(const BigInt&);
    BigInt(int);
    BigInt(const char*);
    BigInt();
    ~BigInt();

    BigInt operator*(const BigInt &other) const; // no sign handling
    BigInt operator+(const BigInt &other) const; // no sign handling
    BigInt operator/(const BigInt &other) const; // no sign handling
    BigInt operator%(const BigInt &other) const; // no sign handling
    BigInt operator-(const BigInt &other) const; // create a sign that is used only to divide, don't care about sign too

    inline unsigned char operator[](int) const;

    bool operator>(const BigInt &other) const;
    bool operator<(const BigInt &other) const;

    bool operator>(unsigned char) const;
    bool operator<(unsigned char) const;

    BigInt operator*(int number); // no sign handling
    BigInt operator/(int number); // no sign handling, touching the number

    BigInt &operator=(const BigInt &other);
    BigInt &operator=(const BigInt &&other);
    
    void toArray(int number, char *storage);

    void set(int);
    void set(unsigned char *, int);
    void set(const char *);

    void setSign(bool);
    void setSize(void);
    char *printableNumber(void);
    bool isNull(void) const;
    void reset(void);
    bool isNeg(void) const;
    
    std::ostream &operator<<(std::ostream& out) const;
    
    inline unsigned char *rawNb(void) const;
    inline int size(void) const;
private:
    void alignR(void); // not used
    void reverse(void); // not used

    static bool cmp(const BigInt&, const BigInt&);

    static BigInt sub(const BigInt&, const BigInt&);
    static BigInt div(const BigInt&, const BigInt&, bool isMod = 0);
    static BigInt add(const BigInt&, const BigInt&);
    static BigInt mul(const BigInt&, const BigInt&);

    static unsigned char divisor(const BigInt &subValue, const BigInt &nb);

    void addOffset(int offset=1);
    void addUnit(unsigned char);

    unsigned char *_nb;
    char *_printable;
    int _size;
    int _printable_size;
    char _sign;
};

std::ostream &operator<<(std::ostream& out, const BigInt &);
bool operator<(unsigned char nb1, const BigInt &);
bool operator>(unsigned char nb1, const BigInt &);

#endif