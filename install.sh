#!/bin/bash
set -e
printf 'AUTHORS:\n- Faruq Alani\n- Luca Modonutti\n- Domitila Oceda\n\n'

cat <<'EOF'
  _  __               _             _                    
 | |/ /              | |           | |                     
 | ' / __ _ _ __ __ _| |_ ___ _   _| |__   __ _            
 |  < / _` | '__/ _` | __/ __| | | | '_ \ / _` |           
 | . \ (_| | | | (_| | |_\__ \ |_| | |_) | (_| |           
 |_|\_\__,_|_|  \__,_|\__|___/\__,_|_.__/ \__,_|       _   
 |_   _|         | |      | | |               (_)     | |  
   | |  _ __  ___| |_ __ _| | |  ___  ___ _ __ _ _ __ | |_ 
   | | | '_ \/ __| __/ _` | | | / __|/ __| '__| | '_ \| __|
  _| |_| | | \__ \ || (_| | | | \__ \ (__| |  | | |_) | |_ 
 |_____|_| |_|___/\__\__,_|_|_| |___/\___|_|  |_| .__/ \__|
                                                | |        
                                                |_|        
EOF

printf '\nBuilding...\n'
printf 'Always make sure to read install scripts before running\n'
mkdir build && cd build/ #making build dir for cmake
CMake ..
make

printf '\nDONE!\n'
printf 'Run with ./build/karatsuba\n'
