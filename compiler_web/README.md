# C/C++ Compiler Visualization Web Interface

A Django + Bootstrap web application to visualize compiler phases (Lexical Analysis, Syntax Analysis, Semantic Analysis) for C/C++ code.

## Features

- **Code Editor**: Syntax-highlighted code editor using CodeMirror
- **Lexical Analysis Visualization**: View all tokens generated from source code
- **Syntax Analysis Visualization**: Interactive parse tree visualization
- **Semantic Analysis**: Variable declarations and semantic error detection
- **Example Programs**: Load example programs from the examples directory
- **Real-time Analysis**: Analyze your code and see compiler phases in action

## Setup

### Prerequisites

- Python 3.8+
- Django 4.2+
- The compiler must be built (run `./build.sh` in the parent directory)

### Installation

1. Install Python dependencies:
```bash
cd compiler_web
pip install -r requirements.txt
```

2. Make sure the C/C++ analyzer is built:
```bash
cd ..
./build_analyzer_cpp.sh
```

3. Run database migrations (if needed):
```bash
cd compiler_web
python manage.py migrate
```

4. Start the development server:
```bash
python manage.py runserver
```

5. Open your browser and navigate to `http://localhost:8000`

## Usage

1. Enter your C/C++ code in the editor
2. Click "Analyze" to perform lexical, syntax, and semantic analysis
3. View the results:
   - **Lexical Analysis**: See all tokens with their types, values, and line numbers
   - **Syntax Analysis**: Explore the parse tree (AST) structure
   - **Semantic Analysis**: Check variable declarations and semantic errors
4. Click "Examples" to load example C/C++ programs

## Project Structure

```
compiler_web/
├── compiler_web/          # Django project settings
│   ├── settings.py        # Django configuration
│   ├── urls.py            # Main URL routing
│   └── wsgi.py            # WSGI configuration
├── compiler_app/          # Django application
│   ├── views.py           # Compilation logic
│   ├── urls.py            # App URL routing
│   └── templates/         # HTML templates
│       └── compiler_app/
│           ├── base.html  # Base template with Bootstrap
│           └── index.html # Main page
├── temp/                  # Temporary files (created automatically)
├── manage.py              # Django management script
└── requirements.txt       # Python dependencies
```

## Notes

- Temporary files are stored in the `temp/` directory
- The compiler executable is expected at `../build/unn`
- Make sure `nasm` and `gcc` are installed for compilation to work
