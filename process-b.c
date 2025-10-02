#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSG_KEY 0x1234
#define MAX_TEXT 128

struct chat_msg {
    long mtype;
    int sender_id;
    char text[MAX_TEXT];
};

int main() {
    int msgid = msgget(MSG_KEY, 0666);
    if (msgid == -1) 
    {
        perror("msgget");
        exit(1);
    }

    struct chat_msg msg;

    printf("Process B started. Waiting for messages...\n");

    while (1) {
        if (msgrcv(msgid, &msg, sizeof(msg) - sizeof(long), 1, 0) == -1) {
            perror("msgrcv");
            break;
        }
        printf("Friend: %s", msg.text);

        msg.mtype = 2; 
        msg.sender_id = 2;
        printf("You: ");
        fflush(stdout);
        if (fgets(msg.text, MAX_TEXT, stdin) == NULL) 
        {
            break;
        }
        msgsnd(msgid, &msg, sizeof(msg) - sizeof(long), 0);
    }

    return 0;
}
