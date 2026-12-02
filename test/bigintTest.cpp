#include "../include/BigInt.hpp"
#include <iostream>


int main(int ac, char **av)
{
    unsigned char n1 = 5;
    unsigned char *nb1 = &n1;

    BigInt bigint1(nb1, 1);

    bigint1 * 5;
    bigint1 * 5;
    bigint1 / 5;
    bigint1 * 5;
    bigint1 * 5;
    bigint1 / 5;
    bigint1 * 5;
    bigint1 * 5;
    bigint1 * 5;
    char * printable = bigint1.printableNumber();

    std::cout << bigint1 << std::endl;
    std::cout << printable << std::endl;
    
    bigint1 * 100;
    bigint1 * 100;
    bigint1 * 100;
    bigint1 * 100;
    bigint1 * 100;
    bigint1 * 100;
    bigint1 * 100;
    bigint1 * 100;
    bigint1 * 100;
    bigint1 * 100;
    bigint1 / 3;

    printable = bigint1.printableNumber();
    std::cout << bigint1 << std::endl;
    std::cout << printable << std::endl;


    std::cout << " addition " << std::endl;

    BigInt bigint3(nb1, 1);
    BigInt bigint4(nb1, 1);

    bigint3 + bigint4;


    printable = bigint3.printableNumber();
    std::cout << bigint3 << std::endl;
    std::cout << printable << std::endl;

    bigint4 = bigint4 * 10000;
    bigint3 + bigint4;
    bigint3 + bigint4;

    bigint3 * 0;

    printable = bigint3.printableNumber();
    std::cout << "bigint 3 * 0: " <<bigint3 << std::endl;
    std::cout << printable << std::endl;

    std::cout << " Multiplication " << std::endl;

    unsigned char n2 = 78;
    unsigned char *nb2 = &n2;
    unsigned char n3 = 56;
    unsigned char nb3[] = {0x1, 0x0};

    BigInt bigint5(nb3, 2);
    BigInt bigint6(nb3, 2);

    // printable = bigint3.printableNumber();
    BigInt r = bigint6 * bigint5;
    // BigInt *r2 = r * r;
    std::cout << r << std::endl;
    std::cout << r.printableNumber() << std::endl;

    unsigned char nb4[] = {0x1, 0x54, 0x54};

    BigInt a(nb4, sizeof(nb4));
    std::cout << "what is a : " << a.printableNumber() << std::endl;

    BigInt b = a * a * a * a * a * a * a * a;
    std::cout << b << std::endl;
    std::cout << b.printableNumber() << std::endl;

    b = a * a;
    std::cout << b << std::endl;
    std::cout << b.printableNumber() << std::endl;

    BigInt c = b * b;
    std::cout << c << std::endl;
    std::cout << c.printableNumber() << std::endl;

    std::cout << (a * a * a * a * a * a * a * a) << std::endl;

    std::cout << " test createation " << std::endl;

    char str[] ="12345678901234567890";
    BigInt nbStr(str);

    std::cout << nbStr << std::endl;
    std::cout << "from str: "<< nbStr.printableNumber() << std::endl;

    BigInt nbInt(87124);

    std::cout << nbInt << std::endl;
    std::cout << "from int: " << nbInt.printableNumber() << std::endl;

    std::cout << " Comparaison " << std::endl;

    std::cout << nbInt.printableNumber() << " > " << nbStr.printableNumber() << " : " << (int)(nbInt > nbStr) << std::endl;
    std::cout << nbStr.printableNumber() << " > " << nbInt.printableNumber() << " : " << (int)(nbStr > nbInt) << std::endl;
    std::cout << nbInt.printableNumber() << " < " << nbStr.printableNumber() << " : " << (int)(nbInt < nbStr) << std::endl;
    std::cout << nbStr.printableNumber() << " > " << nbInt.printableNumber() << " : " << (int)(nbStr > nbInt) << std::endl;
    std::cout << nbInt.printableNumber() << " < " << nbInt.printableNumber() << " : " << (int)(nbInt < nbInt) << std::endl;
    std::cout << nbStr.printableNumber() << " < " << nbStr.printableNumber() << " : " << (int)(nbStr < nbStr) << std::endl;

    unsigned char nb10[] = {0x1, 0x54, 0x54};
    unsigned char nb11[] = {0x1, 0x54, 0x53};
    unsigned char nb12[] = {0x13, 0x54, 0x53};

    BigInt n10(nb10, sizeof(nb10));
    BigInt n11(nb11, sizeof(nb11));
    BigInt n12(nb12, sizeof(nb12));

    std::cout << n10.printableNumber() << " < " << n11.printableNumber() << " : " << (int)(n10 < n11) << std::endl;
    std::cout << n11.printableNumber() << " < " << n12.printableNumber() << " : " << (int)(n11 < n12) << std::endl;
    std::cout << n12.printableNumber() << " < " << n10.printableNumber() << " : " << (int)(n12 < n10) << std::endl;
    
    std::cout << n10.printableNumber() << " > " << n11.printableNumber() << " : " << (int)(n10 > n11) << std::endl;
    std::cout << n11.printableNumber() << " > " << n12.printableNumber() << " : " << (int)(n11 > n12) << std::endl;
    std::cout << n12.printableNumber() << " > " << n10.printableNumber() << " : " << (int)(n12 > n10) << std::endl;
    
    std::cout << " Soustraction " << std::endl;
    
    BigInt sub1(65536);
    BigInt sub2(65536);

    r = sub1 - sub2;
    std::cout << r << std::endl;
    std::cout << sub1.printableNumber() << " - " << sub2.printableNumber() << " = "<< r.printableNumber() << std::endl;

    sub1.set("654321");
    sub2.set("54321");

    r = sub1 - sub2;
    std::cout << r << std::endl;
    std::cout << sub1.printableNumber() << " - " << sub2.printableNumber() << " = "<< r.printableNumber() << std::endl;

    unsigned char d[] = {24, 200, 200};
    unsigned char e[] = {1, 240, 245};
    sub1.set(d, sizeof(d));
    sub2.set(e, sizeof(e));

    r = sub1 - sub2;
    std::cout << r << std::endl;
    std::cout << sub1.printableNumber() << " - " << sub2.printableNumber() << " = "<< r.printableNumber() << std::endl;

    // std::cout << "this should be 1 :::::::::::::::::::::::::::: "<< (sub2 - sub1).isNeg() << std::endl;
    r = sub2 - sub1;
    std::cout << r << std::endl;
    std::cout << sub2.printableNumber() << " - " << sub1.printableNumber() << " = "<< r.printableNumber() << std::endl;

    std::cout << " Division " << std::endl;
    
    sub1.set("654321");
    nbStr.set(str);

    r = nbStr / sub1;
    std::cout << r << std::endl;
    std::cout << nbStr.printableNumber() << " / " << sub1.printableNumber() << " = "<< r.printableNumber() << std::endl;

    r = nbStr % sub1;
    std::cout << r << std::endl;
    std::cout << nbStr.printableNumber() << " % " << sub1.printableNumber() << " = "<< r.printableNumber() << std::endl;

}
