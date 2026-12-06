#!/usr/bin/env python3
# -*- coding: UTF-8 -*-
import json
import os, sys
import datetime, time, random
from typing import Any, Dict, Text


def write_json_config_to_env(config: Dict[Text, Any], get_first_best_key) -> None:
    # Write the JSON config to the environment.
    for key in config:
        # If the key is the DeepSeek API key, set the environment variable
        # 'DEEPSEEK_API_KEY' to the value of the key.
        if key == 'deepseek_api_key':
            os.environ['DEEPSEEK_API_KEY'] = str(config[key])
        # If the key is the DeepSeek base URL, set 'DEEPSEEK_BASE_URL'.
        elif key == 'base_url':
            os.environ['DEEPSEEK_BASE_URL'] = str(config[key])
        # If the key is the model id, set 'DEEPSEEK_MODEL'.
        elif key == 'model':
            os.environ['DEEPSEEK_MODEL'] = str(config[key])
        # If the key is 'proxy', set the proxy-related environment variables.
        elif key == 'proxy':
            os.environ['DEEPSEEK_PROXY'] = str(config[key])
            os.environ["http_proxy"] = str(config[key])
            os.environ["https_proxy"] = str(config[key])
        # Otherwise, set the environment variable to the value of the key.
        else:
            os.environ[key] = str(config[key])


def load_json_config(get_first_best_key) -> Dict[Text, Any]:
    # Load the JSON config from the config.json file.
    # returns the path to the current directory
    current_path = os.path.dirname(__file__)
    try:
        # opens config.json file in read mode
        with open(current_path+'/config.json', 'r') as f:
            # loads the config file into the variable config
            config = json.load(f)
            # calls the function write_json_config_to_env and passes the config variable as a parameter
            write_json_config_to_env(config, get_first_best_key)
            # returns the config variable
            return config
    except FileNotFoundError:
        print("Config file not found.")
        sys.exit(-1)
        return {}
    except json.decoder.JSONDecodeError:
        print("JSON file is not valid.")
        return {}
