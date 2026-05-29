#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Shows welcome message
void showWelcome()
{
    printf("\n");
    printf("=================================\n");
    printf("      WELCOME TO THE GAME        \n");
    printf("         GUESS THE NUMBER        \n");
    printf("=================================\n");
    printf("I've picked a number...\n");
    printf("Try to guess it!\n");
    printf("=================================\n\n");
}

// Hint: how close the number is
void giveHint(int guess, int secret, int attempts)
{
    int diff = guess - secret;
    if (diff < 0) diff = -diff;  // absolute value
    
    printf("Attempt #%d: ", attempts);
    
    if (diff == 0)
    {
        printf("*** VICTORY! ***\n");
    }
    else if (diff <= 2)
    {
        printf("*** ON FIRE! *** Off by %d\n", diff);
    }
    else if (diff <= 5)
    {
        printf("HOT! Off by %d\n", diff);
    }
    else if (diff <= 10)
    {
        printf("WARM... Off by %d\n", diff);
    }
    else
    {
        printf("COLD. Off by %d\n", diff);
    }
}

// Function for one game, returns number of attempts
int playGame(int maxNumber)
{
    int secret = rand() % maxNumber + 1;  // Number from 1 to maxNumber
    int guess;
    int attempts = 0;
    
    printf("I've picked a number from 1 to %d\n\n", maxNumber);
    
    do
    {
        printf("Enter your guess: ");
        scanf("%d", &guess);
        attempts++;
        
        giveHint(guess, secret, attempts);
        
        if (guess < secret)
        {
            printf("   >>> The number is HIGHER\n\n");
        }
        else if (guess > secret)
        {
            printf("   <<< The number is LOWER\n\n");
        }
        
    } while (guess != secret);
    
    return attempts;
}

// Shows high score table
void showHighscores(int scores[], int count)
{
    printf("\n========== HIGH SCORES ==========\n");
    for (int i = 0; i < count; i++)
    {
        printf("  Game %d: %d attempts\n", i + 1, scores[i]);
    }
    printf("==================================\n");
}

int main()
{
    srand(time(NULL));  // Initialize random numbers
    
    // Storage for high scores (max 10 games)
    int highscores[10];
    int gameCount = 0;
    char playAgain = 'y';
    
    showWelcome();
    
    while (playAgain == 'y' || playAgain == 'Y')
    {
        // Difficulty settings
        int difficulty;
        int maxNumber;
        
        printf("Choose difficulty:\n");
        printf("  1. Easy (1-10)\n");
        printf("  2. Medium (1-20)\n");
        printf("  3. Hard (1-50)\n");
        printf("Your choice: ");
        scanf("%d", &difficulty);
        
        switch (difficulty)
        {
            case 1: maxNumber = 10; break;
            case 2: maxNumber = 20; break;
            case 3: maxNumber = 50; break;
            default: 
                printf("Medium selected by default\n");
                maxNumber = 20;
        }
        
        // Play the game
        int attempts = playGame(maxNumber);
        
        // Save result if there's space
        if (gameCount < 10)
        {
            highscores[gameCount] = attempts;
            gameCount++;
            printf("\n[+] Your result: %d attempts! [+]\n", attempts);
            
            // Show if it's a new record
            int best = attempts;
            for (int i = 0; i < gameCount - 1; i++)
            {
                if (highscores[i] < best)
                    best = highscores[i];
            }
            if (attempts == best)
                printf("[***] NEW RECORD! [***]\n");
        }
        else
        {
            printf("\nHigh score table is full!\n");
        }
        
        showHighscores(highscores, gameCount);
        
        printf("\nPlay again? (y/n): ");
        scanf(" %c", &playAgain);
        printf("\n");
    }
    
    printf("\nThanks for playing! Goodbye!\n");
    return 0;
}