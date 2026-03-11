#!/bin/bash

echo "========================================"
echo "  Compiling C Projects"
echo "========================================"
echo ""

# Check for GCC
if command -v gcc &> /dev/null; then
    echo "Using GCC compiler..."
    echo ""
    
    echo "Compiling Project 1..."
    if gcc -Wall -Wextra -std=c99 project1_student_record.c -o project1; then
        echo "[SUCCESS] Project 1 compiled successfully"
    else
        echo "[ERROR] Project 1 compilation failed"
    fi
    echo ""
    
    echo "Compiling Project 2..."
    if gcc -Wall -Wextra -std=c99 project2_text_intelligence.c -o project2; then
        echo "[SUCCESS] Project 2 compiled successfully"
    else
        echo "[ERROR] Project 2 compilation failed"
    fi
    echo ""
    
    echo "Compiling Project 3..."
    if gcc -Wall -Wextra -std=c99 project3_device_monitoring.c -o project3; then
        echo "[SUCCESS] Project 3 compiled successfully"
    else
        echo "[ERROR] Project 3 compilation failed"
    fi
    echo ""
    
    echo "========================================"
    echo "Compilation complete!"
    echo ""
    echo "Run the programs:"
    echo "  ./project1"
    echo "  ./project2"
    echo "  ./project3"
    echo "========================================"
    
elif command -v clang &> /dev/null; then
    echo "Using Clang compiler..."
    echo ""
    
    echo "Compiling Project 1..."
    if clang -Wall -Wextra -std=c99 project1_student_record.c -o project1; then
        echo "[SUCCESS] Project 1 compiled successfully"
    else
        echo "[ERROR] Project 1 compilation failed"
    fi
    echo ""
    
    echo "Compiling Project 2..."
    if clang -Wall -Wextra -std=c99 project2_text_intelligence.c -o project2; then
        echo "[SUCCESS] Project 2 compiled successfully"
    else
        echo "[ERROR] Project 2 compilation failed"
    fi
    echo ""
    
    echo "Compiling Project 3..."
    if clang -Wall -Wextra -std=c99 project3_device_monitoring.c -o project3; then
        echo "[SUCCESS] Project 3 compiled successfully"
    else
        echo "[ERROR] Project 3 compilation failed"
    fi
    echo ""
    
    echo "========================================"
    echo "Compilation complete!"
    echo ""
    echo "Run the programs:"
    echo "  ./project1"
    echo "  ./project2"
    echo "  ./project3"
    echo "========================================"
    
else
    echo "[ERROR] No C compiler found!"
    echo ""
    echo "Please install GCC or Clang:"
    echo "  Ubuntu/Debian: sudo apt-get install gcc"
    echo "  macOS: xcode-select --install"
    echo "  Fedora/RHEL: sudo dnf install gcc"
    echo ""
fi
