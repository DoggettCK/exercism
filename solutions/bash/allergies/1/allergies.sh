#!/usr/bin/env bash

declare -A allergen_scores=(
    ["eggs"]=1
    ["peanuts"]=2
    ["shellfish"]=4
    ["strawberries"]=8
    ["tomatoes"]=16
    ["chocolate"]=32
    ["pollen"]=64
    ["cats"]=128
)

allergic_to() {
    local score=$1
    local allergen=$2

    allergen_score=${allergen_scores[$allergen]}
    if (( score & allergen_score )); then
        echo "true"
    else
        echo "false"
    fi
}

list_allergies() {
    local score=$1
    local allergens=("eggs" "peanuts" "shellfish" "strawberries" "tomatoes" "chocolate" "pollen" "cats")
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
