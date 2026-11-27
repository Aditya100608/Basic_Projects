#include <cs50.h>
#include <stdio.h>

#define AMEXprefix1 34
#define AMEXprefix2 37
#define AMEXcount 15
#define VISAprefix 4
#define VISAcount1 13
#define VISAcount2 16
#define MASTERCARDprefix1 51
#define MASTERCARDprefix2 52
#define MASTERCARDprefix3 53
#define MASTERCARDprefix4 54
#define MASTERCARDprefix5 55
#define MASTERCARDcount 16
//Defining  all the conditional values

int count_of_no(long number);
long starting_numbers(int count, long number);
int luhn_algorithm(long number);
bool validation(int sum);
string classification(int count, long first_two_digit, bool condition);
// All Function Declaration

int main(void)                                      // Main Function
{
    long number = get_long("Number: ");
    int sum = luhn_algorithm(number);
    int count = count_of_no(number);
    long first_two_digit = starting_numbers(count, number);
    bool condition = validation(sum);
    string result = classification(count, first_two_digit, condition);


    printf("%s\n", result);
}

long starting_numbers(int count, long number)        //Starting Numbers Extraction Function
{
    int n = 0;
    while (n < count - 2)
    {
        number = number / 10;
        n++;
    }
    return number;
}

int luhn_algorithm(long number)                   // This is the function which calculate the value of sum according to the luhns's algorithm
{
    int product = 0;
    int sum = 0;
    int count = 1;

    while (number > 0)
    {
        if (count%2 == 0)
        {
            product = 2 * (number % 10);
        }
        else
        {
            product = number % 10;
        }

        if (product >= 10 && product <= 18 )
        {
            while (product > 0)
            {
                sum += product % 10;
                product = product / 10;
            }
        }
        else
        {
            sum += product;
        }
        number  = number / 10;
        count++;
    }
    return sum;
}

int count_of_no(long number)                           //This function counts the digits of the given number
{
    int count = 0;
    while (number > 0)
    {
        number = number / 10;
        count++;
    }
    return count;
}

string classification( int count, long first_two_digit, bool condition)
{
    string result;
    long first_one_digit = first_two_digit / 10;

    if ((first_two_digit == AMEXprefix1 || first_two_digit == AMEXprefix2) && count == AMEXcount && condition)
    {
        result = "AMEX";
    }
    else if (first_one_digit == VISAprefix && (count == VISAcount1 || count == VISAcount2) && condition )
    {
        result = "VISA";
    }
    else if ((first_two_digit == MASTERCARDprefix1 || first_two_digit == MASTERCARDprefix2 || first_two_digit == MASTERCARDprefix3 ||
              first_two_digit == MASTERCARDprefix4 || first_two_digit == MASTERCARDprefix5) &&
             (count == MASTERCARDcount) && condition )
    {
        result = "MASTERCARD";
    }
    else
    {
        result = "INVALID";
    }
    return result;
}

bool validation(int sum)
{
    bool condition_check = !(sum % 10);

    return condition_check;
}
