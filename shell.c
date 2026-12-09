#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

char *words[64];

void StringToWords(char s[]) {
  memset(words, 0, sizeof(words));
  int j = 0, k = 0;
  int l = strlen(s);
  char st[64] = {0};
  for (int i = 0; i <= l; i++) {
    if (s[i] != ' ' && s[i] != '\0' && s[i] != '\t') {
      st[k++] = s[i];
    } else {
      while (s[i + 1] == ' ' || s[i + 1] == '\t' || s[i + 1] == '\0')
        i++;
      if (strlen(st) != 0) {
        st[k] = '\0';
        words[j++] = strdup(st);
        k = 0;
        memset(st, 0, sizeof(st));
      }
    }
  }
}

int main() {
  char prompt[1024];
  while (1) {
    printf("ZYN > ");
    if (fgets(prompt, sizeof(prompt), stdin) == NULL)
      continue;
    else
      prompt[strcspn(prompt, "\n")] = '\0';
    if (!strcmp(prompt, "exit"))
      break;
    StringToWords(prompt);
    pid_t p = fork();
    if (p == 0) {
      execvp(words[0], words);
      perror("error");
      _exit(1);
    } else if (p > 0) {
      pid_t w = waitpid(p, NULL, 0);
      if (w == -1)
        perror("waiting failed!");
    } else {
      perror("fork failed");
      _exit(EXIT_FAILURE);
    }
  }
  return 0;
}
