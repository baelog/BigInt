#include "../include/BigInt.hpp"
#include "../include/str.h"
#include <memory>
#include <cstring>
#include <string>

BigInt::BigInt(unsigned char *nb, int size): _printable(NULL), _size(size), _printable_size(0), _sign(0)
{
    _nb = (unsigned char*)malloc(sizeof(unsigned char) * (MAX_BIGINT_SIZE + 1));
    
    this->set(nb, size);
}

BigInt::BigInt(const BigInt &nb) : _printable(NULL), _size(nb.size()), _printable_size(0), _sign(nb.isNeg())
{
    unsigned char *rawNb = nb.rawNb();
    
    _nb = (unsigned char*)malloc(sizeof(unsigned char) * (MAX_BIGINT_SIZE + 1));
    memcpy(_nb, rawNb, MAX_BIGINT_SIZE + 1);

}

BigInt::BigInt() : _printable(NULL), _size(0), _printable_size(0) , _sign(0)
{
    _nb = (unsigned char*)malloc(sizeof(unsigned char) * (MAX_BIGINT_SIZE + 1));

    memset(_nb, 0, MAX_BIGINT_SIZE + 1);
}

BigInt::BigInt(int nb) : _printable(NULL), _size(0), _printable_size(0), _sign(0)
{
    _nb = (unsigned char*)malloc(sizeof(unsigned char) * (MAX_BIGINT_SIZE + 1));

    this->set(nb);
}

BigInt::BigInt(const char *nb) : _printable(NULL), _size(0), _printable_size(0), _sign(0)
{
    _nb = (unsigned char*)malloc(sizeof(unsigned char) * (MAX_BIGINT_SIZE + 1));
    
    this->set(nb);

}

void BigInt::reverse(void)
{
    unsigned char *end = _nb + MAX_BIGINT_SIZE;
    unsigned char *str = _nb + MAX_BIGINT_SIZE - _size;

    while (str < end) {
        *str ^= *end;
        *end ^= *str;
        *str ^= *end;

        end--;
        str++;
    }
}

void BigInt::alignR(void)
{
    int size = _size;
    for (int i = 0; size >= 0; i++, size--) {
        _nb[MAX_BIGINT_SIZE - i] = _nb[size];
        _nb[size] = 0;
    }
}

BigInt::~BigInt()
{
    if (_printable)
        free(_printable);
    free(_nb);
}

std::ostream &BigInt::operator<<(std::ostream& out) const
{
    for (int i = MAX_BIGINT_SIZE - _size + 1; i < MAX_BIGINT_SIZE; ++i)
        out << (int)_nb[i] << " ";
    out << (int)_nb[MAX_BIGINT_SIZE];
    return out;
}

BigInt BigInt::operator*(const BigInt &other) const
{
    return mul(*this, other);
}

BigInt BigInt::operator+(const BigInt &other) const
{
    return add(*this, other);
}

BigInt BigInt::operator*(int number)
{
    BigInt ret;
    unsigned char *rawRet = ret.rawNb();
    unsigned int result = 0;
    int i = 0;

    for (; i < _size; i++) {
        result = (int)_nb[MAX_BIGINT_SIZE - i] * number + result;
        rawRet[MAX_BIGINT_SIZE - i] = result & BASE;
        result >>= BASE_LENGHT;
    }
    while (result) {
        rawRet[MAX_BIGINT_SIZE - i] = result & BASE;
        result >>= BASE_LENGHT;

        i++;
    }
    ret.setSize();

    return ret;
}

BigInt BigInt::operator/(int number)
{
    int rest = 0;

    for (int i = 1; i <= _size; i++) {
        rest = (rest << BASE_LENGHT) | _nb[MAX_BIGINT_SIZE - (_size - i)];

        _nb[MAX_BIGINT_SIZE - (_size - i)] = rest / number;
        rest = rest % number;
        
    }
    this->setSize();
    return *this;
}

void BigInt::toArray(int number, char *storage)
{
    int rest = 0;

    for (int i = 1; i <= _size; i++) {
        rest = (rest << BASE_LENGHT) | _nb[MAX_BIGINT_SIZE - (_size - i)];

        _nb[MAX_BIGINT_SIZE - (_size - i)] = rest / number;
        rest = rest % number;
    }
    if (!this->isNull())
        this->toArray(number, storage + 1);
    else
        *(storage + 1) = '-' * _sign;
    *storage = rest + '0';
}

void BigInt::setSize(void)
{
    int i = 0;
    unsigned char *nb = _nb;
    while (!*nb && i < MAX_BIGINT_SIZE) {
        *nb++;
        i++;
    }
    _size = MAX_BIGINT_SIZE - i + 1;
}


char *BigInt::printableNumber(void)
{
    this->setSize();
    int size = _size * 3 + 3;
    BigInt cpy(*this);

    if (!_printable) {
        _printable = (char *)malloc(sizeof(char) * size);
        _printable_size = size;
    }
    if (size > _printable_size) {
        _printable = (char *)realloc(_printable, sizeof(char) * size);
        _printable_size = size;
    }

    memset(_printable, 0, size);

    cpy.toArray(10, _printable);
    strrev(_printable);
    
    return _printable;
}

bool BigInt::isNull(void) const
{
    for (int i = 0; i <= MAX_BIGINT_SIZE; i++)
        if (_nb[i])
            return false;
    return true;
}

std::ostream &operator<<(std::ostream& out, const BigInt &bigint)
{
    return (bigint << out);
}

unsigned char *BigInt::rawNb(void) const
{
    return _nb;
}

int BigInt::size(void) const
{
    return _size;
}

BigInt &BigInt::operator=(const BigInt &other)
{
    memcpy(_nb, other.rawNb(), MAX_BIGINT_SIZE + 1);
    _size = other.size();

    setSign(other.isNeg());

    return *this;
}

BigInt &BigInt::operator=(const BigInt &&other)
{
    memcpy(_nb, other.rawNb(), MAX_BIGINT_SIZE + 1);
    _size = other.size();

    this->setSign(other.isNeg());

    return *this;
}


bool BigInt::cmp(const BigInt &nb1, const BigInt &nb2)
{
    unsigned char *rawNb1 = nb1.rawNb();
    unsigned char *rawNb2 = nb2.rawNb();
    int size1 = nb1.size();
    int size2 = nb2.size();

    if (!nb1.isNeg() && nb2.isNeg())
        return false;
    if (nb1.isNeg() && !nb2.isNeg())
        return true;
    if (size1 != size2)
        return (size1 > size2);
    
    while (size1 && ((int)rawNb1[MAX_BIGINT_SIZE - size1] == (int)rawNb2[MAX_BIGINT_SIZE - size1])) {
        size1--;
    }

    if (nb1.isNeg()) {
        return ((int)rawNb1[MAX_BIGINT_SIZE - size1] < (int)rawNb2[MAX_BIGINT_SIZE - size1]);
    }
    return ((int)rawNb1[MAX_BIGINT_SIZE - size1] > (int)rawNb2[MAX_BIGINT_SIZE - size1]);
}

bool BigInt::operator>(const BigInt &other) const
{
    return cmp(*this, other);
}

bool BigInt::operator<(const BigInt &other) const
{
    return cmp(other, *this);
}

void BigInt::set(int nb)
{
    this->reset();

    while (nb) {
        _nb[MAX_BIGINT_SIZE - _size] = nb & BASE;
        nb >>= BASE_LENGHT;
        _size++;
    }
}
void BigInt::set(unsigned char *nb, int size)
{
    this->reset();

    for (int i = 0; size; i++) {
        _nb[MAX_BIGINT_SIZE - i] = nb[size - 1];
        size--;
        _size++;
    }
}
void BigInt::set(const char *nb)
{
    this->reset();

    std::string number(nb);

    while (number != "0") {
        int remainder = 0;
        for (size_t i = 0; i < number.size(); ++i) {
            int current = remainder * 10 + (number[i] - '0');

            number[i] = (current >> BASE_LENGHT) + '0';
            remainder = current & BASE;
        }
        _nb[MAX_BIGINT_SIZE - _size] = remainder;
        size_t first = number.find_first_not_of('0');

        if (first == std::string::npos)
            break;

        number.erase(0, first);
        _size++;
    }
    this->setSize();
}

BigInt BigInt::operator-(const BigInt &other) const
{
    if (*this > other)
        return sub(*this, other);
    BigInt res = sub(other, *this);
    if (!res.isNull())
        res.setSign(true);

    return res;
}

BigInt BigInt::sub(const BigInt &nb1, const BigInt &nb2)
{
    BigInt result(nb1);
    unsigned char *rawNb1 = result.rawNb();
    unsigned char *rawNb2 = nb2.rawNb();
    unsigned int remainder = 0;
    int carry = 0;

    for (int i = 0; i <= nb1.size(); i++) {
        remainder = (rawNb1[MAX_BIGINT_SIZE - i] < rawNb2[MAX_BIGINT_SIZE - i] + carry) << BASE_LENGHT;
        
        remainder = (remainder | (int)rawNb1[MAX_BIGINT_SIZE - i]) - (carry + (int)rawNb2[MAX_BIGINT_SIZE - i]);

        carry = (rawNb1[MAX_BIGINT_SIZE - i] < rawNb2[MAX_BIGINT_SIZE - i] + carry);

        rawNb1[MAX_BIGINT_SIZE - i] = remainder;
    }

    result.setSize();
    return result;
}

BigInt BigInt::add(const BigInt &nb1, const BigInt &nb2)
{
    BigInt ret;
    unsigned char *rawNb1 = nb1.rawNb();
    unsigned char *rawNb2 = nb2.rawNb();
    unsigned char *rawRet = ret.rawNb();
    unsigned int result = 0;
    int i = 0;
    int max_size = nb1.size() > nb2.size() ? nb1.size() : nb2.size();

    for (; i < max_size; i++) {
        result = (int)rawNb1[MAX_BIGINT_SIZE - i] + rawNb2[MAX_BIGINT_SIZE - i] + result;
        rawRet[MAX_BIGINT_SIZE - i] = result & BASE;
        result >>= BASE_LENGHT;
    }

    while (result) {
        rawRet[MAX_BIGINT_SIZE - i] = result & BASE;
        result >>= BASE_LENGHT;
        i++;
    }
    ret.setSize();
    return ret;
}

BigInt BigInt::mul(const BigInt &nb1, const BigInt &nb2)
{
    BigInt result;
    unsigned char *resultNumber = result.rawNb();
    unsigned char *rawNb1 = nb1.rawNb();
    unsigned char *rawNb2 = nb2.rawNb();
    int calcul = 0;
    int resultPos = 0;

    for (int i = 0; i < nb1.size(); i++) {
        resultPos = i;
        for (int j = 0; j < nb2.size(); j++) {
            calcul = (int)rawNb1[MAX_BIGINT_SIZE - i] * (int)rawNb2[MAX_BIGINT_SIZE - j] + calcul + (int)resultNumber[MAX_BIGINT_SIZE - resultPos];

            resultNumber[MAX_BIGINT_SIZE - resultPos] = calcul & BASE;
            calcul >>= BASE_LENGHT;
            resultPos++;
        }
        while (calcul) {
            calcul += (int)resultNumber[MAX_BIGINT_SIZE - resultPos];
            resultNumber[MAX_BIGINT_SIZE - resultPos] = calcul & BASE;
            calcul >>= BASE_LENGHT;
            resultPos++;
        }
    }
    result.setSize();

    return result;
}

void BigInt::setSign(bool sign)
{
    _sign = (int)sign;
}

void BigInt::reset(void)
{
    _size = 0;
    memset(_nb, 0, MAX_BIGINT_SIZE + 1);
}

void BigInt::addOffset(int offset)
{
    for (int size = MAX_BIGINT_SIZE - _size; size <= MAX_BIGINT_SIZE; size++) {
        _nb[size - offset] = _nb[size];
        _nb[size] = 0;
    }
    _size++;
}

void BigInt::addUnit(unsigned char unit)
{
    _nb[MAX_BIGINT_SIZE] = unit;
}

BigInt BigInt::operator/(const BigInt &other) const
{
    return div(*this, other);
}

BigInt BigInt::div(const BigInt &nb1, const BigInt &nb2, bool isMod)
{
    BigInt result;
    BigInt subValue;
    unsigned char quotient = 0;

    for (int i = MAX_BIGINT_SIZE - nb1.size(); i <= MAX_BIGINT_SIZE; i++) {
        subValue.addOffset();
        subValue.addUnit(nb1[i]);
        subValue.setSize();
        quotient = divisor(subValue, nb2);

        if (quotient > 0) {
            subValue = subValue - (nb2 * quotient);
        }
        result.addOffset();
        result.addUnit(quotient);
    }
    return isMod ? subValue : result;
}

unsigned char BigInt::divisor(const BigInt &subValue, const BigInt &nb)
{
    BigInt r;
    u_char quotient = BASE;
    u_char padding = 0x1 << (BASE_LENGHT - 1);

    r = (subValue - (nb * quotient));
    while (padding && (r > nb)) {
        if (!r.isNeg())
            quotient ^= (padding | (padding << 1));
        else
            quotient ^= padding;
        padding >>= 1;
        if (padding)
            r = (subValue - (nb * quotient));

    }
    return quotient;
}

inline unsigned char BigInt::operator[](int pos) const
{
    return (_nb[pos]);
}

bool BigInt::operator>(unsigned char other) const
{
    return (_size > 1 || ((_nb[MAX_BIGINT_SIZE] > other) && _size <= 1));
}

bool BigInt::operator<(unsigned char other) const
{
    return (_size <= 1 && _nb[MAX_BIGINT_SIZE] < other);
}

bool operator<(unsigned char nb1, const BigInt &nb2)
{
    return nb2 > nb1;
}

bool operator>(unsigned char nb1, const BigInt &nb2)
{
    return nb2 < nb1;
}

bool BigInt::isNeg(void) const
{
    return _sign;
}

BigInt BigInt::operator%(const BigInt &other) const
{
    return div(*this, other, true);
}
