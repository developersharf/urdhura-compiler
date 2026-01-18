#!/bin/bash

# Start the Django development server
cd "$(dirname "$0")"
python3 manage.py runserver
