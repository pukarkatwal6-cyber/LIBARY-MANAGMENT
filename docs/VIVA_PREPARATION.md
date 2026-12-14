# LibraNova — Viva Preparation

## Short project explanation

“Our project is LibraNova, a Multi-Media Library Management System. Unlike a normal library system that stores only books, LibraNova can manage books, movies, music, games and custom media categories. It supports physical items and digital-access licences. We used C structures and binary file handling in the backend, and HTML, CSS and JavaScript for a separate frontend.”

## Common viva questions

**1. Why did you choose a multi-media library system?**  
A traditional library project is common. We expanded the idea to include different media types and both physical and digital resources.

**2. Which programming language is used for the backend?**  
C.

**3. What is a structure in C?**  
A structure is a user-defined data type that groups variables of different data types under one name.

**4. Which structures are used?**  
`Media`, `Member` and `Loan`.

**5. Why use one `Media` structure for different categories?**  
The common fields such as title, creator, category, format, year and availability are shared. The category is stored as text, allowing custom categories without creating a new structure for each type.

**6. How are physical and digital resources distinguished?**  
The `isDigital` field is 0 for physical and 1 for digital. The transaction mode is also recorded.

**7. What is file handling?**  
File handling allows a program to store and retrieve information from files so data remains available after the program closes.

**8. Why use binary files?**  
Binary files allow structures to be written and read directly using `fwrite()` and `fread()`.

**9. What is the purpose of `fopen()`?**  
It opens a file in a selected mode, such as read (`rb`), append (`ab`) or read/write (`rb+`).

**10. What does `fread()` do?**  
It reads binary data from a file into memory.

**11. What does `fwrite()` do?**  
It writes data from memory into a file.

**12. Why is `fseek()` used?**  
It changes the file position. In this project it helps move back to the current record so it can be updated.

**13. What happens when a physical item is issued?**  
The available-copy count decreases and a transaction record is saved.

**14. What happens when a physical item is returned?**  
The transaction is marked returned and the available-copy count increases.

**15. How does a custom category work?**  
The category is stored in a character array. The user can type a category such as “Research Papers” or “Documentaries”.

**16. Does the system store actual movies, music or game files?**  
No. It stores catalogue information and tracks copies or digital licences. It does not host or stream media content.

**17. Is the frontend connected to the C backend?**  
Yes. A local Node.js server passes validated input to the C program and translates its output into JSON.

**18. What is localStorage?**  
It is a browser feature that stores small amounts of data locally for a website.

**19. What is the role of HTML, CSS and JavaScript?**  
HTML provides page structure, CSS controls appearance and layout, and JavaScript handles frontend interactions and HTTP requests.

**20. What can be added in the future?**  
Login, barcode scanning, overdue alerts and a database can also be added.
