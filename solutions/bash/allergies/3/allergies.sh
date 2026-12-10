#!/usr/bin/env bash

allergens=(eggs peanuts shellfish strawberries tomatoes chocolate pollen cats)

has_allergen_bit() {
    local score=$1 index=$2
    (( score & (1 << index) ))
}

allergic_to() {
    local score=$1 allergen=$2

    for i in "${!allergens[@]}"; do
        [[ ${allergens[i]} == "$allergen" ]] || continue

        if has_allergen_bit "$score" "$i"; then
            echo "true"
        else
            echo "false"
        fi
        return
    done

    echo "false"
}

list_allergies() {
    local score=$1
    local result=()

    for i in "${!allergens[@]}"; do
        has_allergen_bit "$score" "$i" && result+=("${allergens[i]}")
    done

    echo "${result[@]}"
}

main() {
    case "$2" in
        "allergic_to") allergic_to "$1" "$3" ;;
        "list") list_allergies "$1" ;;
        *)
            echo "Invalid command. Use 'allergic_to' or 'list'." >&2
            exit 1
            ;;
    esac
}

main "$@"
