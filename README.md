# Assumptions– Task 2a: Social Media Platform ADT

1. Each user command is entered on a *separate line* in the terminal.
2. *Usernames, **captions, **comments, and **replies* are considered *single-word strings* without spaces.
3. Only *one platform instance* exists at a time; all operations act on this single global platform.
4. Posts are stored in *reverse chronological order* (the newest post appears first).
5. When a post is deleted, all its associated *comments and replies* are automatically deleted and their memory freed.
6. Invalid indices (e.g., viewing a non-existent post or comment) display an appropriate message instead of terminating the program.
7. The program assumes all commands follow the correct input format as described in the problem statement.
8. The bonus *Reply ADT* behaves like a nested linked list inside the corresponding comment.
9. Dynamic memory allocation (malloc and free) is used; no file I/O or persistent storage is implemented.
10. The program terminates when end-of-file (EOF) is reached or the user closes the terminal.
