#include <stdio.h>
#include <string.h>

void checkAccess() {
    char buffer[8];
    int isAdmin = 0;

    printf("Enter your name: ");
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return;
    }
    buffer[strcspn(buffer, "\n")] = '\0';

    printf("Hello, %s\n", buffer);

    if (isAdmin != 0) {
        printf("Admin access granted!\n");
    } else {
        printf("Standard user access.\n");
    }
}

int main() {
    checkAccess();
    return 0;
}
