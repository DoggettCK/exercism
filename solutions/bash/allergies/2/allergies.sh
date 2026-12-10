#!/usr/bin/env bash

allergens=(eggs peanuts shellfish strawberries tomatoes chocolate pollen cats)

allergic_to() {
    local score=$1
    local allergen=$2

    for i in "${!allergens[@]}"; do
        if [[ "${allergens[$i]}" == "$allergen" ]]; then
            local allergen_score=$((2 ** i))
            if (( score & allergen_score )); then
                echo "true"
                return
            else
                echo "false"
                return
            fi
        fi
    done
}

list_allergies() {
    local score=$1
    local result=()

    for allergen in "${allergens[@]}"; do
        if [[ $(allergic_to "$score" "$allergen") == "true" ]]; then
            result+=("$allergen")
        fi
    done

    echo "${result[@]}"
}

main() {
    case "$2" in
        "allergic_to")
            allergic_to "$1" "$3"
            ;;
        "list")
            list_allergies "$1"
            ;;
        *)
            echo "Invalid command. Use 'allergic_to' or 'list'."
            exit 1
            ;;
    esac
}

main "$@"
