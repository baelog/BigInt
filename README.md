# BigInt class
A C++ large numbers project class

## Overview

This project’s objective was not to store values in plain text formats such as strings to perform operations.
Feel free to contact me if something needs to be added, or fork or upgrade it.
I am far from an expert, so maybe some features could be greatly improved.

The values are not stored in string format but in base 256 format, which compresses the value by log256 ≈ 2.4...
The limit value is 256^42^-1, which is actually near 1*10^100^

## Features

- All basic operations such as `+`, `-`, `/`, `*`, and `%` are working for all positive numbers.
- In addition, there are comparisons such as `>` and `<`
- You can actually copy a class and create a new one from values that come from an **int**, **unsigned char []** and **char []**

## Exemple

```C++
unsigned  char  nb1[] = {0x1, 0x00, 0x00};
int nb2 = 2;
char nb3[] = "4";

BigInt a(nb1, sizeof(nb1));
BigInt b(nb2);
BigInt c(nb3);

BigInt d = a * b * c;

std::cout << "result in base 256: " << d << std::endl;
```

## Not implemented

- Basic operations do not handle negative numbers
- Signs must be added after the creation of the number; the only case where a sign is generated is after a subtraction because it's needed for the division.
- Boolean operators `>=` , `>`
- **All operators that lead to an attribution are not implemented**, such as `+=` or `/=`
- Exponential notation is not included.
- Dynamic memory, it's stuck at 41 Bytes for every object + all attributes



