#include <stdio.h>

double calcrepayment(double loan, double interestRate, int years)
{
    if (loan <= 0 || years == 0) {     // base case
    return 0;
}

    double interest = loan * interestRate / 100.0;
    double yearlyinstallment = loan / years; 
    double remainingLoan = loan + interest - yearlyinstallment;

    printf("Year %d: Remaining loan = %.2f\n", years, remainingLoan);

    double nextYearsPayment = calcrepayment(remainingLoan, interestRate, years - 1);     //recursion

    double totalPayment = yearlyinstallment + nextYearsPayment;
    return totalPayment;
}

int main()
{
    double loan = 100000;
    double interestRate = 5;
    int years = 3;
    
    printf("Repayment schedule:\n");
    double total = calcrepayment(loan, interestRate, years);
    printf("\nTotal repayment = %.2f\n", total);

return 0;
}

//recursion is used as each year’s repayment depends on the remaining loan from the previous year.
//base case: when the loan becomes zero or number of years finishes. 
//In the recursive case, interest is added, the yearly installment is subtracted, and the new remaining loan is passed again into the function. 
//Recursion works well here because loan amounts reduce step by step, and the function naturally follows this yearly pattern. 
//Extra yearly payments can also be handled easily by subtracting an additional amount before making the next recursive call.
