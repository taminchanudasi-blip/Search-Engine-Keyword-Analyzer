#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_TEXT 10000
#define MAX_KEYWORDS 10
#define MAX_WORD 100


int countKeywordOccurrences(const char *text, const char *keyword) 
{
    int count = 0;
    const char *temp = text;
    while ((temp = strstr(temp, keyword)) != NULL) 
    {
        count++;
        temp += strlen(keyword);
    }
    return count;
}

void checkGrammarErrors(const char *text) 
{
    int missingPeriod = 0;
    int repeatedSpaces = 0;
    int incorrectCapitalization = 0;
    char prevChar = '\0';

    for (int i = 0; text[i] != '\0'; i++) 
    {
        
        if (prevChar != '\0' && (prevChar == '.' || prevChar == '?' || prevChar == '!') && text[i] != ' ' && islower(text[i])) 
        {
            incorrectCapitalization++;
        }

    
        if (text[i] == ' ' && prevChar == ' ') 
        {
            repeatedSpaces++;
        }


        if (text[i + 1] == '\0' && text[i] != '.' && text[i] != '?' && text[i] != '!') 
        {
            missingPeriod++;
        }

        prevChar = text[i];
    }

    printf("\n--- Grammar Check Results ---\n");
    printf("Missing periods at the end of sentences: %d\n", missingPeriod);
    printf("Repeated spaces: %d\n", repeatedSpaces);
    printf("Sentences with incorrect capitalization: %d\n", incorrectCapitalization);
    printf("-----------------------------\n");
}

int main() {
    char text[MAX_TEXT] = "";
    char keywords[MAX_KEYWORDS][MAX_WORD];
    int keywordCount, choice;
    char confirm;
    char repeat;

    do {
        
        memset(text, 0, sizeof(text));

        printf("Search Engine Keyword Analyzer with Grammar Checker\n");
        printf("Choose an input method:\n");
        printf("1. Upload a text file\n");
        printf("2. Type the text manually\n");
        printf("Enter your choice (1 or 2): ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            
            char filename[100];
            printf("Enter the file name (e.g., document.txt): ");
            scanf("%s", &filename);
            getchar();

        
            printf("You entered '%s' as the file name. Are you sure? (y/n): ", filename);
            scanf("%c", &confirm);
            getchar();
            if (confirm == 'n' || confirm == 'N') 
            {
                printf("Aborting this round...\n");
                continue; 
            }

            FILE *file = fopen(filename, "a+");
            if (file == NULL) {
                printf("Error: Unable to open file '%s'. Please check the file name and try again.\n", filename);
                continue; 
            }
            printf("Reading from file...\n");
            fread(text, sizeof(char), MAX_TEXT, file);
            fclose(file);
        } else if (choice == 2) 
        {
            
            printf("Type the text (end with ENTER):\n");
            fgets(text, MAX_TEXT, stdin); 

        
            printf("You typed the text: \"%s\"\n", text);
            printf("Are you sure? (y/n): ");
            scanf("%c", &confirm);
            getchar();
            if (confirm == 'n' || confirm == 'N') {
                printf("Aborting this round...\n");
                continue; 
            }
        } else {
            printf("Invalid choice. Exiting...\n");
            return 1;
        }

    
        printf("How many keywords do you want to search for (1 to %d)? ", MAX_KEYWORDS);
        scanf("%d", &keywordCount);
        getchar();

         if (keywordCount < 1 || keywordCount > MAX_KEYWORDS) 
        {
            printf("Invalid number of keywords. Please choose between 1 and %d.\n", MAX_KEYWORDS);
            continue;
        }

    
        for (int i = 0; i < keywordCount; i++) 
        {
            printf("Enter keyword %d: ", i + 1);
            fgets(keywords[i], MAX_WORD, stdin);
            keywords[i][strcspn(keywords[i], "\n")] = '\0';
        }
              for (int i = 0; i < keywordCount; i++) 
        {
            int count = countKeywordOccurrences(text, keywords[i]);
            printf("The keyword '%s' was found %d time(s) in the text.\n", keywords[i], count);
        }

        checkGrammarErrors(text);
        printf("Do you want to perform another round? (y/n): ");
        scanf(" %c", &repeat);
        getchar();

    } while (repeat == 'y' || repeat == 'Y');

    printf("Thank you for using the Search Engine Keyword Analyzer. Goodbye!\n");
    return 0;
}

