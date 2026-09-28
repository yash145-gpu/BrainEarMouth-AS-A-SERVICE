for dir in "$@"; do
    mkdir -p "$dir"
    rm -f "$dir"/{E2B,B2M,B2U,U2B}
    touch "$dir"/{E2B,B2M,B2U,U2B}
done
exit 0
