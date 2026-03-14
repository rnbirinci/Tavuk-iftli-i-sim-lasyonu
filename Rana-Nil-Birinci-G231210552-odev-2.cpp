/****************************************************************************
**					        SAKARYA ÜNİVERSİTESİ
**			       BİLGİSAYAR VE BİLİŞİM BİLİMLERİ FAKÜLTESİ
**				        BİLGİSAYAR MÜHENDİSLİĞİ BÖLÜMÜ
**				          PROGRAMLAMAYA GİRİŞİ DERSİ
**
**				ÖDEV NUMARASI....: 2
**				ÖĞRENCİ ADI......: Rana Nil Birinci
**				ÖĞRENCİ NUMARASI.: g231210552
**				DERS GRUBU.......: 2. Öğretim B grubu
****************************************************************************/

#include <iostream>
#include <iomanip>
#include <ctime>
#include <cstdlib>

using namespace std;

const int MAX_CHICKEN = 500;

class Chicken
{
private:
    int daysOnFarm;
    int daysWoEggs; // Days without laying eggs
    int totalEggs;

public:
    // Constructor initializes all member variables to zero
    Chicken() : daysOnFarm(0), daysWoEggs(0), totalEggs(0) {}

    // Simulates the laying of eggs by the chicken
    int layEggs()
    {
        daysOnFarm++;

        // New chickens won't lay eggs in the first 3 days
        if (daysOnFarm <= 3)
        {
            return 0;
        }

        // Generate a random number of eggs laid (0-2)
        int laidEggs = rand() % 3;

        // If no eggs are laid, increment the days without eggs
        if (laidEggs == 0)
        {
            daysWoEggs++;
            return 0;
        }

        daysWoEggs = 0;

        // Add the laid eggs to the total
        totalEggs += laidEggs;
        return laidEggs;
    }

    // Simulates the consumption of seeds by the chicken in grams
    int consumeFeed()
    {
        // Generate a random seed consumption between 100 and 120 grams
        int seedGr = rand() % 21 + 100;
        return seedGr;
    }

    // Checks if the chicken has not laid eggs for 3 or more consecutive days
    bool checkDaysWoEggs() const
    {
        return daysWoEggs >= 3;
    }

    // Checks if the chicken has laid a total of 100 or more eggs
    bool checkTotalEggs() const
    {
        return totalEggs >= 100;
    }

    // Resets the chicken's state after being slaughtered and replaced
    void reset()
    {
        daysOnFarm = 0;
        daysWoEggs = 0;
        totalEggs = 0;
    }
};

class Farm
{
private:
    double balance;                // Current balance of the farm
    int chickenCount;              // Number of chickens on the farm
    double seedKgPrice;            // Price per kilogram of seeds
    double eggPrice;               // Sale price per egg
    double chickenPrice;           // Purchase price per chicken
    double seedAmount;             // Total seeds available in grams
    Chicken chickens[MAX_CHICKEN]; // Array of Chicken objects

public:
    // Constructor to initialize the farm with given parameters
    Farm(
        double reqBalance,
        int reqChickenNumber,
        double reqSeedKgPrice,
        double reqEggPrice,
        double reqChickenPrice) : balance(reqBalance),
                                  chickenCount(reqChickenNumber),
                                  seedKgPrice(reqSeedKgPrice),
                                  eggPrice(reqEggPrice),
                                  chickenPrice(reqChickenPrice),
                                  seedAmount(700000.0) // Initialize seedAmount to 700,000 grams (700 kg)
    {
        // Ensure the number of chickens does not exceed the maximum limit
        if (chickenCount > MAX_CHICKEN)
        {
            cout << "Chicken count exceeds maximum limit of " << MAX_CHICKEN << ". Setting to " << MAX_CHICKEN << "." << endl;
            chickenCount = MAX_CHICKEN;
        }

        // Deduct the cost of purchasing chickens from the balance
        balance -= chickenCount * chickenPrice;

        // Deduct the cost of purchasing initial seeds (700 kg)
        balance -= 700 * seedKgPrice;
    }

    // Simulates the farm operations over a specified number of days
    void makeSimulation(int dayCount)
    {
        cout << left << setw(7) << "Day"
             << left << setw(23) << "Seed Consumption(g)"
             << left << setw(7) << "Egg"
             << left << setw(23) << "Slaughtered Chicken"
             << left << setw(19) << "Daily Income($)"
             << left << setw(20) << "Daily Expense($)"
             << left << setw(17) << "Seeds Left(g)"
             << left << setw(13) << "Balance($)" << endl;

        cout << left << setw(7) << string(4, '-')
             << left << setw(23) << string(19, '-')
             << left << setw(7) << string(3, '-')
             << left << setw(23) << string(19, '-')
             << left << setw(19) << string(16, '-')
             << left << setw(20) << string(17, '-')
             << left << setw(17) << string(13, '-')
             << left << setw(13) << string(10, '-') << endl;

        // Temporary array to mark chickens that need to be slaughtered
        bool slaughtingSign[MAX_CHICKEN] = {false};

        // Loop through each day of the simulation
        for (int day = 1; day <= dayCount; day++)
        {
            double dailySeedConsumption = 0.0;
            int dailyLayedEggs = 0;
            int slaughteredChickenCount = 0;
            double dailyIncome = 0.0;
            double dailyExpense = 0.0;

            // Process each chicken for egg laying and seed consumption
            for (int i = 0; i < chickenCount; i++)
            {
                dailySeedConsumption += chickens[i].consumeFeed();
                dailyLayedEggs += chickens[i].layEggs();
            }

            // Calculate income from eggs
            dailyIncome += dailyLayedEggs * eggPrice;

            // Deduct the consumed seeds from the total seed amount
            seedAmount -= dailySeedConsumption;

            // Reset the slaughtering signs before determining which chickens to slaughter
            for (int i = 0; i < chickenCount; i++)
            {
                slaughtingSign[i] = false;
            }

            // Identify chickens that need to be slaughtered based on conditions
            for (int i = 0; i < chickenCount; i++)
            {
                if (chickens[i].checkDaysWoEggs() || chickens[i].checkTotalEggs())
                {
                    slaughtingSign[i] = true;
                }
            }

            // Slaughter identified chickens and handle replacements
            for (int i = 0; i < chickenCount; i++)
            {
                if (slaughtingSign[i])
                {
                    // Calculate income from slaughtering the chicken
                    double slaughteringIncome = chickenPrice / 2.0;
                    dailyIncome += slaughteringIncome;

                    // Add the cost of purchasing a new chicken as a replacement
                    dailyExpense += chickenPrice;

                    // Reset the chicken's state after replacement
                    chickens[i].reset();
                    slaughteredChickenCount++;
                }
            }

            // Check if the seed amount is below 70,000 grams (70 kg) and purchase more if needed
            if (seedAmount < 70000.0)
            {
                seedAmount += 700000.0;            // Add 700,000 grams (700 kg)
                dailyExpense += 700 * seedKgPrice; // Cost of purchasing 700 kg of seeds
            }

            // Update the farm's balance with income and expenses
            balance += dailyIncome;
            balance -= dailyExpense;

            // Print the daily report
            cout << right << setw(4) << day
                 << right << setw(22) << fixed << setprecision(2) << dailySeedConsumption
                 << right << setw(7) << dailyLayedEggs
                 << right << setw(23) << slaughteredChickenCount
                 << right << setw(19) << fixed << setprecision(2) << dailyIncome
                 << right << setw(20) << fixed << setprecision(2) << dailyExpense
                 << right << setw(17) << fixed << setprecision(2) << seedAmount
                 << right << setw(13) << fixed << setprecision(2) << balance << endl;

            // Check if the farm has gone bankrupt
            if (balance < 0)
            {
                cout << "You have gone bankrupt.." << endl;
                return;
            }
        }
    }
};

int main()
{
    // Initialize random number generator with current time
    srand(static_cast<unsigned int>(time(NULL)));

    // Initial parameters for the farm simulation
    double balance;
    int chickenCount;
    double seedKgPrice;
    double eggPrice;
    double chickenPrice;
    int dayCount;

    cout << "Enter starting balance: ";
    cin >> balance;

    cout << "Enter chicken count on farm (max 500): ";
    cin >> chickenCount;

    if (chickenCount > MAX_CHICKEN)
    {
        chickenCount = MAX_CHICKEN;
    }

    cout << "Enter seed price per kilogram: ";
    cin >> seedKgPrice;

    cout << "Enter egg sale price: ";
    cin >> eggPrice;

    cout << "Enter chicken purchase price: ";
    cin >> chickenPrice;

    cout << "Enter simulation duration (days): ";
    cin >> dayCount;

    // Create a Farm object with the specified parameters
    Farm farm(balance, chickenCount, seedKgPrice, eggPrice, chickenPrice);

    // Run the simulation for the specified number of days
    farm.makeSimulation(dayCount);

    return 0;
}