# LibraNova — Project Overview

## 1. Introduction

Libraries and resource centres increasingly manage different kinds of media, not only printed books. A campus may provide books, films, music collections, computer games, magazines, research papers and digital learning resources. Managing all of these separately can make it difficult to search for items, track availability and maintain records.

**LibraNova** is a multi-media library management system designed as a BIT first-semester C programming project. It provides one catalogue for different media categories and supports both physical items and digital-access licences.

## 2. Objectives

- To maintain a digital catalogue of different media resources.
- To allow the administrator to add built-in or custom categories.
- To distinguish physical items from digital resources.
- To keep track of total and available copies/licences.
- To register library members.
- To record physical loans and digital-access periods.
- To demonstrate fundamental C programming and file handling.

## 3. Scope

Example categories include Books, Movies, Music, Games, Magazines, Research Papers and Documentaries. The category field is text-based, so an administrator can enter another category without changing the C structure.

Physical examples include printed books, DVDs, CDs and game discs. Digital examples include e-books, licensed music files, digital films, downloadable learning materials and software/game licences. The system stores catalogue metadata and licence counts; it does not store or distribute the actual media content.

## 4. System data structures

### Media

| Field | Purpose |
|---|---|
| `id` | Unique record number |
| `title` | Media title |
| `creator` | Author, director, artist or developer |
| `category` | Built-in or custom category |
| `format` | Paperback, DVD, MP3, PDF, etc. |
| `platform` | PC, PlayStation, web, N/A, etc. |
| `releaseYear` | Release or publication year |
| `isDigital` | 0 for physical, 1 for digital |
| `totalCopies` | Total physical copies or digital licences |
| `availableCopies` | Currently available copies/licences |
| `active` | Whether the catalogue record is active |

### Member

Stores a member ID, name, email and active status.

### Loan

Stores a transaction ID, media ID, member ID, transaction mode, start date, due/expiry date, returned status and active status.

## 5. File handling

The C backend uses binary files:

- `media.dat` stores `Media` structures.
- `members.dat` stores `Member` structures.
- `loans.dat` stores `Loan` structures.

`fwrite()` appends new records. `fread()` reads records. `fseek()` moves to a record so an existing structure can be updated. The files are created in a `data` folder when the program starts.

## 6. Main modules

1. Dashboard — counts active media, members, available copies and open transactions.
2. Media management — add, list, search, edit and deactivate media.
3. Member management — register and list members.
4. Circulation — create physical loans and digital-access transactions.
5. Returns — close a physical loan and restore an available copy.
6. Reports — summarize physical/digital inventory and copies/licences.

## 7. Physical and digital workflow

**Physical:** Add a physical record → register a member → create a physical loan → available copies decrease → return the item → available copies increase.

**Digital:** Add a digital record → register a member → create a digital-access transaction → available licences decrease. The access period is recorded with a due/expiry date. Use End access to release a licence manually. Dates are reminders.

## 8. Frontend

The HTML/CSS/JavaScript frontend provides a dark responsive dashboard, catalogue, member list, transaction list and reports. JavaScript sends JSON to a local Node.js adapter. The adapter calls the compiled C program, which manages the binary records.

## 9. Future enhancements

- Add secure administrator/member login.
- Add overdue alerts and configurable fine rules.
- Add category-specific optional metadata such as ISBN, director, artist, game platform and language.
- Add barcode/QR support and exportable reports.
- Add database storage when the team has learned database programming.

## 10. Conclusion

LibraNova demonstrates how structures, functions, loops, conditional statements, pointers and binary file handling can be combined to build a practical multi-media catalogue. Its custom category field makes it expandable without requiring a separate C structure for every media category.
