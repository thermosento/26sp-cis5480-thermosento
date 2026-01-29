#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
  printf("Hello! This is just a sample file to make sure that things work\n");
  printf("You should be able to compile this with the `make` command\n");
  printf("You should then be able to run the program by doing either: \n");
  printf("  `./hello`  \n");
  printf("  `./check_setup/hello`  \n");
  printf("Your syntax highlighting should also work for this file\n");

  printf("The next line that prints is the secret you need for the check-in:\n");

  int array[] = { 1735289167, 1866604655, 1869049449, 1920287264, 2053208673, 8565};
  printf("%s\n", (char*) array);
  
  return EXIT_SUCCESS;
}
