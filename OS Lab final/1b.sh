#!/bin/bash

opt=1

while [ "$opt" -lt 6 ]
do
    echo -e "\n===== ADDRESS BOOK MENU ====="
    echo "1. Create Address Book"
    echo "2. View Records"
    echo "3. Insert New Record"
    echo "4. Delete a Record"
    echo "5. Modify a Record"
    echo "6. Exit"
    echo "============================="
    echo -n "Enter your choice: "
    read opt

    case $opt in

    1)
        echo -n "Enter filename: "
        read fileName

        # If file exists, remove it
        if [ -e "$fileName" ]; then
            rm "$fileName"
        fi

        echo -e "NAME\t\tNUMBER\t\t\tADDRESS" >> "$fileName"
        echo "==========================================================" >> "$fileName"

        cont=1
        while [ "$cont" -gt 0 ]
        do
            echo -n "Enter Name: "
            read name

            echo -n "Enter Phone Number of $name: "
            read number

            echo -n "Enter Address of $name: "
            read address

            echo -e "$name\t$number\t\t$address" >> "$fileName"

            echo -n "Enter 0 to Stop, 1 to Enter Next: "
            read cont
        done
        ;;

    2)
        echo -e "\n----- Address Book Contents -----"
        if [ -e "$fileName" ]; then
            cat "$fileName"
        else
            echo "No file found. Please create an address book first."
        fi
        ;;

    3)
        if [ ! -e "$fileName" ]; then
            echo "No file found. Please create an address book first."
        else
            echo -n "Enter Name: "
            read name

            echo -n "Enter Phone Number of $name: "
            read number

            echo -n "Enter Address of $name: "
            read address

            echo -e "$name\t$number\t\t$address" >> "$fileName"
            echo "Record inserted successfully."
        fi
        ;;

    4)
        if [ ! -e "$fileName" ]; then
            echo "No file found. Please create an address book first."
        else
            echo -n "Enter Name or Phone Number to Delete: "
            read pattern

            temp="temp.txt"
            grep -v "$pattern" "$fileName" > "$temp"
            mv "$temp" "$fileName"

            echo "Record deleted successfully (if it existed)."
        fi
        ;;

    5)
        if [ ! -e "$fileName" ]; then
            echo "No file found. Please create an address book first."
        else
            echo -n "Enter Name or Phone Number to Modify: "
            read pattern

            temp="temp.txt"
            grep -v "$pattern" "$fileName" > "$temp"
            mv "$temp" "$fileName"

            echo -n "Enter New Name: "
            read name

            echo -n "Enter Phone Number of $name: "
            read number

            echo -n "Enter Address of $name: "
            read address

            echo -e "$name\t$number\t\t$address" >> "$fileName"
            echo "Record modified successfully."
        fi
        ;;

    6)
        echo "Exiting Address Book Program..."
        exit 0
        ;;

    *)
        echo "Invalid Option! Please choose between 1–6."
        ;;
    esac
done

