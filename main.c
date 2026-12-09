#include <stdio.h>   // Gives us tools for reading files and showing words.
#include <string.h>  // Gives us tools for looking for words in text.

int main(int argc, char *argv[]) {
    // The computer starts running our program here.

    if (argc != 2) {
        // We expect one extra thing when starting the program:
        // the name of the PythonHaters file to read.
        printf("Usage: ph <source-file>\n");
        return 1; // Stop. The user didn't give us a file name.
    }

    FILE *file = fopen(argv[1], "r");
    // Open the file whose name was given.
    // The "r" means "read it."

    if (file == NULL) {
        // If we couldn't open the file, tell the user and stop.
        printf("Could not open file: %s\n", argv[1]);
        return 1;
    }

    char line[1024];
    // Make a little text box that can hold one line at a time.

    while (fgets(line, sizeof(line), file) != NULL) {
        // Read a line from the file.
        // Keep doing this while there are still lines to read.

        char *text = strstr(line, "system.print(\"");
        // Look on this line for the words system.print(".
        // If found, remember where the message begins.

        if (text == NULL) {
            // If those words aren't on this line, skip to the next line.
            continue;
        }

        text += strlen("system.print(\"");
        // Move past system.print(" so we're pointing at the message itself.

        char *end = strchr(text, '"');
        // Look for the next quotation mark.
        // That mark tells us where the message ends.

        if (end == NULL) {
            // If there was no closing quotation mark, the instruction is broken.
            printf("Error: missing closing quote\n");
            fclose(file); // Close the file before stopping.
            return 1;
        }

        *end = '\0';
        // Put a special "stop here" marker where the closing quote was.

        printf("%s\n", text);
        // Show the message on the screen.
    }

    fclose(file);
    // We're done reading, so close the file.

    return 0;
    // Tell the computer the program finished successfully.
}