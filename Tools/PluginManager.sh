#!/bin/bash

plugin_dirs_arr=$(find . -type d -name '*.plugin')

hdl=$(find . -type f -name 'HeaderDirList.sh')
header_dirs=$($hdl .)

plugins_dir="./plugins"
plugins_path=()
path=""
pi=0

#Reformat path to plugin directory
for i in ${plugin_dirs_arr[@]}; do
    path=${i/'./Raytracer'/$plugins_dir};
    plugins_path[$pi]+=$path;
    pi=$((pi + 1))
done;

#Display plugins list
echo "Plugins List:"
for i in ${plugins_path[@]}; do 
    echo -e "\t$i"
done

#Load list of recently modified plugins
  #Code here
  #Code here
  #Code here
  #Code here
#END

#Update plugins dynamic libs
for i in ${!plugins_path[@]}; do
    echo $i
    mkdir -p ${plugins_path[i]%/*}
    g++ $header_dirs -fPIC -shared $(find ${plugin_dirs_arr[i]} -type f -name '*.cpp') -o ${plugins_path[i]}'.so'
done
