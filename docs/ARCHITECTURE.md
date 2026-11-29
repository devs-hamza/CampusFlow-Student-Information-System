# Architecture

## Application variants

CampusFlow contains two C++ entry points that use the same `data_storage/` files.

### Browser application

`src/server.cpp` implements a small HTTP server. It binds to the loopback address `127.0.0.1` on port `8080`, handles local browser requests, reads and writes the text records, and generates the HTML responses. The browser assets are served from `web/` and the favicon is served from `resources/`.

Request flow:

1. The server starts and binds to the local loopback interface.
2. A browser sends a request to the local server.
3. The server selects the matching route.
4. The handler reads records from `data_storage/`, applies the requested operation, and saves changes where applicable.
5. The server returns an HTML or static asset response.

### Console application

`src/console/Student_Information_System.cpp` is the original menu-driven implementation. It provides a terminal workflow for student, course, enrollment, and grade operations. Its student-registration path includes a focused dynamic-allocation example.

## Persistence

Both applications use plain text files:

- `students.txt`
- `courses.txt`
- `enrollments.txt`
- `grades.txt`

The console and browser programs are separate processes but share the same relative paths. Launch them from the repository root (the supplied batch scripts do this) and do not run both at once.

## Design boundaries

This project is a local demonstration, not a production student-record platform. It has no authentication or role-based permissions, and its flat-file persistence is not suitable for concurrent multi-user workloads.
