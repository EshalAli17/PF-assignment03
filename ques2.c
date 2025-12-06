#include <stdio.h>

int calcFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets)
{
    // base case
    if (fuel <= 0 || planet > totalPlanets) {
    return fuel;
}

    fuel -=consumption;
    fuel +=recharge;

    if (planet % 4 == 0){
	 fuel += solarBonus;
}
    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);
    // recursive 
    int afterNextPlanet = calcFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets);

    int finalFuel= afterNextPlanet;
    return finalFuel;
}

int main()
{                   //assuming random values
    int fuel = 1000 ,consumption = 150,recharge = 70,solarBonus = 120,totalPlanets = 8;

    printf("Fuel Tracking:\n");
    int finalFuel = calcFuel(fuel, consumption, recharge, solarBonus, 1, totalPlanets);

    printf("\nFuel left = %d\n", finalFuel);

    if (finalFuel > 0)
        printf("Journey completed\n");
    else
        printf("Spacecraft failed (out of fuel)\n");

    return 0;
}

