#!/bin/bash

# Stop all running Containers
docker kill $(docker ps -q)
