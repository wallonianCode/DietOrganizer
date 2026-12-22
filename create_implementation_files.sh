#!/usr/bin/env bash

set -euo pipefail

INCLUDE_DIR="backend/include/DietManager"
SOURCE_DIR="backend/src"

# Check whether the include directory exists.
if [[ ! -d "$INCLUDE_DIR" ]]; then
    echo "Error: Include directory not found: $INCLUDE_DIR"
    exit 1
fi

# Iterate over all .hpp files, including those in subdirectories.
# read: The read command reads input and stores it in a variable.
# -r  : Normally, read interprets backslashes as escape characters.
#       The -r option disables that behavior.
# -d ' ': The -d option specifies the delimiter that terminates the 
#         input. Under "input" is understood, "one input unit", which 
#         means in our case "one filename".
#         ' ' is the null character ('\0'). By default, read 
#         makes use of the newline character. In our case, this is 
#         a problem because filename in Ubuntu might contain spaces 
#         & newline characters.
# IFS  : Internal Field Separator.
# 			 It determines how bash splits input into fields.
# 			 By default, it contains spaces, tabs, and newlines.
# 			 Setting IFS to (empty) prevents read from stripping leading 
# 			 or trailing whitespace from the filename.
# header: Simply the variable receiving the filename.
while IFS= read -r -d '' header; do

    # Obtain the path relative to the DietManager include directory.
    relative_path="${header#"$INCLUDE_DIR"/}"

    # Replace the .hpp extension with .cpp.
    source_file="${SOURCE_DIR}/${relative_path%.hpp}.cpp"

    # Create the corresponding parent directory.
    mkdir -p "$(dirname "$source_file")"

    # Do not overwrite existing implementation files.
    if [[ -f "$source_file" ]]; then
        echo "Skipping existing file: $source_file"
        continue
    fi

    # Create the implementation file.
    include_path="${relative_path%.hpp}.hpp"

    cat > "$source_file" <<EOF
#include <DietManager/${include_path}>

namespace DietManager::$(dirname "$relative_path" | tr '/' ':')
{

}
EOF

    echo "Created: $source_file"
# find    : searches for all .hpp files.
# -print0 : separates the results with null characters.
# < <(...): redirects the output of find into the loop
# read    : retrieves one filename at a time
# IFS=    : preserves whitespaces
# -r      : preserves backslashes
# -d ''   : uses null characters as delimiters
# header  : one filename after the other is stored there.
done < <(find "$INCLUDE_DIR" -type f -name "*.hpp" -print0)

echo "Source generation completed."
