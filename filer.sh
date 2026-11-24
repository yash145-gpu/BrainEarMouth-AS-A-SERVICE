for dir in "$@"; do
    rm -f "$dir"/{E2B,B2M,B2U,U2B}
    mkdir -p "$dir"
    touch "$dir"/{E2B,B2M,B2U,U2B}
done

exit 0
