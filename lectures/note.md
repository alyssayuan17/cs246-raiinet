## LECTURE 1
**temp4.cc**
Read and print all ints from stdin. Ignore all non-ints. Stop at eof.
```c++
import <iostream>;
using namepsace std;

int main(void) {
	int x;
	while (true){
        if (cin >> x) {
            cout << x << endl;
        } else { //read failed
            if (cin.eof()) break;
            else {
                // read failed due to miss-matched input
                cin.clear();
                cout << "Cleared flag" << endl;
                cin.ignore();
            }
        }
    }
}
```
- `cin.clear();` When a read fails, we must acknowledge the fialure before attempting ot read again. 
- `cin.ignore()`To ignore next character

**I/O Manipulators**  
`int x = 95;`  
`cout << hex << x;` printed in hexadecimal  
`cout << dec;` go back to decimal


## LECTURE 2
Strings in C++  
In C, we used null terminated arrays of characters.
- manage length of array ourselves
- making sure \0 isnot overwritten etc.

In C++  
`import <string>;`  
`string s = "h3llo";` //creating a c++ string from a c-style string  
`string s{"hello"};` //uniform initialization  
- automatic memory managment

| Operations  | In C  | In C++ |
| ----------- |-------| -------|
| Comparisons | `strcmp(s1, s2)`| `s1==s2` <, >, != |
| Length     | centered        |   $12 |
| zebra stripes | are neat        |    $1 |
