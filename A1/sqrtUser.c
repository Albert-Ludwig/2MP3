#include <stdio.h>
// Use binary method to calculate the root
double sqrtUser(double number, int n)
{
    // according to the input n to assign a precision (since the precision decides when the loop is stopped). sicne the lowest is n after decimal, so the precision should less than this value.
    double precision = 1.0;
    for (int i = 1; i <= n; i++)
    {
        precision /= 10;
    }
    double result;
    double right, left;
    // no real roots for negative
    if (number < 0)
    {
        printf("neagtive input will not get a real root but a complex number \n");
        return -1;
    }
    // since the 2 roots will solve for equation (one is postive and one is negative), so in order to get the positive root since the
    if (number > 0 && number < 1)
    {                  // if the input is less than 1 then the square root is less than the input number, so switch the up bound and lower bound
        right = 1;     // the right end point of the interval
        left = number; // the left end point of the interval
    }
    else
    {
        right = number; // if the number is bigger than 0 then set the up bound to be number
        left = 0;       // lower bound is 0 since we want a positive root
    }
    // Use binary method to search for the root
    while ((right - left) > precision)
    {                                      // if the range of the interval is less than the given accuracy, then jump out of the loop
        double mid = (left + right) / 2.0; // define the mid point and will do the iteration
        if (mid * mid > number)
        {
            right = mid; // if the mid^2 is > than number then means the mid is larger than actual root, so shift right bound to the left to reduce the value of mid point
        }
        else if (mid * mid < number)
        {
            left = mid; // if the mid^2 is less than number then the mid is less than actual root so shift left bound to the right to increase the mid
        }
        else
        {
            result = mid; // if mid^2=number then mid=root
        }
    }
    // the result is the approximation of the mid point
    result = (left + right) / 2.0;
    return result;
}
int main()
{
    double number;
    int n;

    // input the accuracy and number
    printf("please neter a non-negative number：\n");
    scanf("%lf", &number);
    printf("please enter the desired decimal places：\n");
    scanf("%d", &n);
    // call the function
    double answer = sqrtUser(number, n);
    if (answer != -1)
    {
        printf("number %.16lf has the square root of：%.*lf\n", number, n, answer);
    }
    return 0;
}