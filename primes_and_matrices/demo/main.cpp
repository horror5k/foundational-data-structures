// student needs to write this
#include "include/gen_number.h"
#include "include/post_process.h"
#include "include/print_menu.h"
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <string>

using namespace std;

int main(int argc, char ** argv) {
    srand((unsigned) time(NULL));
    int num;
    int choice;
    // Check if a command line argument was provided and assign it to num using atoi(), else call the random number generator function.

    if (argc > 1) {
        num = atoi(argv[1]);
    } else {
        num = generateNum();
    }
    
    // Print the value of the number

    cout << "The number is: " << num << "\n";
    
    // Print the menu and ingest the choice selected by the user

    while (true) {
        print_menu();

        if (!(cin >> choice)) {
            cout << "Invalid input. Exiting program.\n";
            return 0;
        }

        if (choice == 9) {
            break; 
        }

        switch (choice) {
            case 1: {
                num = doubleNum(num);
                break;
            }
            
            case 2: {
                num = reverseDigit(num);
                break;
            }
            
            case 3: {
                cout << "\nEnter power (2, 3, or 4): ";
                string userExp;
                cin >> userExp;

                if (userExp == "2" || userExp == "3" || userExp == "4") {
                    int exp = stoi(userExp);
                    num = raisePow2_3_4(num, exp); 
                } else {
                    cout << "\nOnly power 2, 3, or 4 is allowed.\n";
                }
                break;
            }
            
            case 4: {
                num = sumDigits(num);
                break;
            }
            
            case 5: {
                if (num >= 10 && num <= 99) {
                    num = raiseFirstDigitPowSecondDigit(num);
                }
                else {
                    cout << "\nThe number must be two digits in length.";
                }
                break;
            }
            
            case 6: {
                if (num >= 100 && num <= 999) {
                    int last = num % 10;
                    if (last <= 4) {
                        num = raiseFirstAndSecondDigitPowThirdDigit(num);
                    } else {
                        cout << "The last digit must be <= 4.\n";
                    }
                } else {
                    cout << "\nThe number must be three digits in length.";
                }
                break;
            }
            
            default: {
                cout << "\nInvalid choice.";
                break;
            }  
        } 
    
        // check for overflow
    
        if (num < 0) {
            cout << "\nOverflow occured!\n";
            num = generateNum();
        }
       
        // check if prime

        if (isNumPrime(num)) {
            cout << "\n" << num << " is prime.\n";
        } else {
            cout << "\n" << num << " is not prime.\n";
        }
        
        // check if zero

        if (num == 0) {
            cout << "The number is now 0. Exiting program.\n";
            return 0;
        }
       
        // call addTen function

        if (num < 10) {
            num = addTen(num);
        }
    }
        
        // repeat

	return 0;
}
