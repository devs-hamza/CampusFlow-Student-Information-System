# Console implementation

`Student_Information_System.cpp` is the original menu-driven C++ console application. Build and run it from the repository root with `run_console.bat` on Windows, or compile it manually using the commands in the root README.

It uses the shared `data_storage/` files. Its student-registration workflow demonstrates allocating a temporary `student` record, passing a pointer to the save function, accessing members through `->`, copying the record through dereferencing, and releasing the allocation.
