#!/bin/bash

# Retrieve Plugins dirs
if [ -z $1 ]; then
    echo "Destination Directory name missing"
    exit 1
fi
find_not=./$1/
find_not+="*"
plugin_dirs_arr=$(find . -type d -name '*.plugin' -not -path "$find_not")
plugins_dir=$1

hdl=$(find . -type f -name 'HeaderDirList.sh')
header_dirs=$($hdl .)

pd_state="UPDATED"

#Create Plugins dir if not found
if ! [ -d $1 ]; then
    printf "Plugin Directory '$1' not found\n"
    printf "Creating $1...\n"
    if mkdir $1; then
        printf "  Success\n"
        pd_state="CREATED"
    else
        printf "  Failure\n"
        exit 1
    fi
    printf "Done\n"
fi

echo "Located Plugin Sources:"
plugin_src=()
for i in ${plugin_dirs_arr[@]}; do
    echo "  ${i##*/}"
    plugin_src+=($i)
done

#Load list of recently modified plugins
modified_plugins_dirs=()
declare last_pmt
declare tmp_plugin
printf "\nLast Build date: $(stat -c %y $plugins_dir)\n"
declare upfile_cnt

for plugin in ${plugin_dirs_arr[@]}; do
    tmp_plugin=${plugin/'./Raytracer'/$plugins_dir}
    if [ -d $tmp_plugin ]; then
        last_pmt=$(stat -c %y $tmp_plugin)
    else
        last_pmt=$(stat -c %y $plugins_dir)
    fi
    upfile_cnt=$(find $plugin -type f -newermt "$last_pmt" | wc -l)
    if [ $upfile_cnt -ne 0 ]; then
        printf "\nPLUGIN '${plugin##*/}' modified\n\n"
        modified_plugins_dirs+=($plugin)
    fi
done

if [ "$pd_state" = "CREATED" ]; then
    for i in ${plugin_src[@]}; do
        modified_plugins_dirs+=($i)
    done
fi

nbr_of_updates=${#modified_plugins_dirs[@]}

echo "Updated Plugins:"
for i in ${modified_plugins_dirs[@]}; do
    echo "  ${i##*/}"
done
printf "\n--[$nbr_of_updates] plugins modified--\n\n"
#END
plugins_path=()
path=""
pi=0

#Reformat path to plugin directory
for i in ${modified_plugins_dirs[@]}; do
    path=${i/'./Raytracer'/$plugins_dir};
    plugins_path[$pi]+=$path;
    pi=$((pi + 1))
done;

#Update plugins dynamic libs
plugin_name=""
build_nbr=0
gpp_status=""
gpp_rt=0
declare src_files
linkers="-lconfig++ -lsfml-graphics -lsfml-window -lsfml-system"

for i in ${!plugins_path[@]}; do
    plugin_name=${plugins_path[i]##*/}
    plugin_name=${plugin_name%.*}
    echo "\$[$(($i + 1))] Plugin:"
    echo "\$[$(($i + 1))] ${plugins_path[i]##*/}"
    mkdir -p ${plugins_path[i]}
    echo "\$[$(($i + 1))] ${modified_plugins_dirs[i]}"
    src_files=$(find ${modified_plugins_dirs[i]} -type f -name '*.cpp')
    g++ $header_dirs -fPIC -shared $src_files -o ${plugins_path[i]}/$plugin_name'.so' $linkers && build_nbr=$((build_nbr + 1))
    gpp_rt=$?
    if [ $gpp_rt -eq 0 ]; then
        gpp_status="SUCCESS"
    else
        gpp_status="FAILURE"
        touch ${modified_plugins_dirs[i]}*
    fi
    printf "\$[$(($i + 1))] $gpp_status\n\n"
done

printf "\n--[$build_nbr] plugins compiled--\n"

exit 0
