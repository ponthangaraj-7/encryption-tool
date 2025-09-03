#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 128

// Function to encrypt or decrypt a file using XOR encryption
void xorEncryptDecrypt(FILE *inputFile, FILE *outputFile, const char *key) {
    int keyLength = strlen(key);
    int keyIndex = 0;
    char ch;

    // Read each character from the input file and XOR it with the key
    while ((ch = fgetc(inputFile)) != EOF) {
        fputc(ch ^ key[keyIndex], outputFile);  // XOR operation
        keyIndex = (keyIndex + 1) % keyLength;  // Loop over key characters
    }
}

// Function to encrypt the file
void encryptFile(const char *inputFilename, const char *outputFilename, const char *key) {
    FILE *inputFile = fopen(inputFilename, "rb");  // Open input file in binary mode
    if (inputFile == NULL) {
        printf("Error opening input file for encryption.\n");
        return;
    }

    FILE *outputFile = fopen(outputFilename, "wb");  // Open output file in binary mode
    if (outputFile == NULL) {
        printf("Error opening output file for encryption.\n");
        fclose(inputFile);
        return;
    }

    xorEncryptDecrypt(inputFile, outputFile, key);  // Encrypt the file

    printf("File encrypted successfully.\n");

    fclose(inputFile);
    fclose(outputFile);
}

// Function to decrypt the file
void decryptFile(const char *inputFilename, const char *outputFilename, const char *key) {
    FILE *inputFile = fopen(inputFilename, "rb");  // Open input file in binary mode
    if (inputFile == NULL) {
        printf("Error opening input file for decryption.\n");
        return;
    }

    FILE *outputFile = fopen(outputFilename, "wb");  // Open output file in binary mode
    if (outputFile == NULL) {
        printf("Error opening output file for decryption.\n");
        fclose(inputFile);
        return;
    }

    xorEncryptDecrypt(inputFile, outputFile, key);  // Decrypt the file

    printf("File decrypted successfully.\n");

    fclose(inputFile);
    fclose(outputFile);
}

// Main function with the user interface
int main() {
    int choice;
    char inputFilename[256], outputFilename[256], key[MAX_KEY_LENGTH];

    printf("File Encryption and Decryption Tool\n");
    printf("1. Encrypt a file\n");
    printf("2. Decrypt a file\n");
    printf("3. Exit\n");

    while (1) {
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // To consume the newline character

        switch (choice) {
            case 1:  // Encrypt a file
                printf("Enter the input file name to encrypt: ");
                fgets(inputFilename, sizeof(inputFilename), stdin);
                inputFilename[strcspn(inputFilename, "\n")] = 0;  // Remove newline

                printf("Enter the output encrypted file name: ");
                fgets(outputFilename, sizeof(outputFilename), stdin);
                outputFilename[strcspn(outputFilename, "\n")] = 0;

                printf("Enter the encryption key: ");
                fgets(key, sizeof(key), stdin);
                key[strcspn(key, "\n")] = 0;

                encryptFile(inputFilename, outputFilename, key);
                break;

            case 2:  // Decrypt a file
                printf("Enter the input encrypted file name: ");
                fgets(inputFilename, sizeof(inputFilename), stdin);
                inputFilename[strcspn(inputFilename, "\n")] = 0;

                printf("Enter the output decrypted file name: ");
                fgets(outputFilename, sizeof(outputFilename), stdin);
                outputFilename[strcspn(outputFilename, "\n")] = 0;

                printf("Enter the decryption key: ");
                fgets(key, sizeof(key), stdin);
                key[strcspn(key, "\n")] = 0;

                decryptFile(inputFilename, outputFilename, key);
                break;

            case 3:  // Exit
                printf("Exiting the program.\n");
                return 0;

            default:
                printf("Invalid choice! Please enter 1, 2, or 3.\n");
        }

        // Prompt for action after completing a task
        printf("\n");
        printf("Press any key to continue...\n");
        getchar();  // Wait for user input before displaying the menu again
    }

    return 0;
}
