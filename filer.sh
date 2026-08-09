mkdir $1
if [ "$#" -lt 1 ]; then
    exit 1
fi
mkdir $1
if [ $? -eq 0 ]; then
touch "$1"/{E2B,B2M,B2U,U2B}
else
	echo "issue or exists"
	rm "$1"/{E2B,B2M,B2U,U2B}
	touch "$1"/{E2B,B2M,B2U,U2B}
	exit 1
fi
