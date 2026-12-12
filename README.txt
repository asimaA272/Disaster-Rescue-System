DISASTER RESCUE & EMERGENCY MANAGEMENT SIMULATOR
Browser edition: C++ (Emscripten/WebAssembly) + HTML/CSS/JavaScript

Requirements: Windows, Git, Emscripten SDK, and Python 3 (for a local static web server).
The C++ logic is compiled to WebAssembly and the UI runs in a browser.

Build from PowerShell in this folder:
  em++ rescue.cpp -std=c++17 -O2 --bind -s WASM=1 -s ALLOW_MEMORY_GROWTH=1 -s MODULARIZE=1 -s EXPORT_NAME=Module -o rescue.js

Run a local web server from this folder:
  py -m http.server 8000

Open:
  http://localhost:8000

Important:
- Browser localStorage is used for persistence on this browser/profile.
- This is a student simulator, not a real emergency dispatch tool.
- It demonstrates emergency inheritance/polymorphism, abstract classes, encapsulation, vehicle inheritance, validation, resource assignment, operations, and persistence in browser storage.
- The assignment also asks for rescue teams/workers, UML, report, and at least 10 test cases; add these deliverables before final submission if not yet implemented.
