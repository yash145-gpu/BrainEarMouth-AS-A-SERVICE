if [ "$#" -lt 2 ]; then
    exit 1
fi
rm -rf $1
rm -rf $2
mkdir $1
mkdir $2
touch "$1"/{E2B,B2M,B2U,U2B,E2M}
touch "$2"/{E2B,B2M,B2U,U2B,E2M}
exit 1
