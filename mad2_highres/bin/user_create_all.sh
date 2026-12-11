#!/bin/bash

usermin=11
usermax=20

for user in $(seq $usermin $usermax); do
    ./user_create.sh $user
done


