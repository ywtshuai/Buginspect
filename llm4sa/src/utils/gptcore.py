#!/usr/bin/env python3
# -*- coding: UTF-8 -*-

import json
import logging
import os
import time
import urllib.error
import urllib.request
from typing import Any, Dict, List


def _repo_root() -> str:
    # <root>/src/utils/gptcore.py -> <root>
    return os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def load_config() -> Dict[str, Any]:
    """Read conf/config.json and return it as a dict."""
    conf_path = os.path.join(_repo_root(), "conf", "config.json")
    with open(conf_path, "r", encoding="utf-8") as f:
        return json.load(f)


def find_best_reply_content(reply_list: List[str]) -> str:
    return reply_list[0]


class BaseChatClass:
    """DeepSeek chat client (OpenAI-compatible API) using only the Python
    standard library. DeepSeek does not support the OpenAI `n` parameter, so
    `n_choices` independent samples are obtained by issuing `n_choices`
    separate requests with identical messages."""

    def __init__(self, conversation_list=None, continuous_talking=True, useOpenKey=False) -> None:
        cfg = load_config()
        self.api_key = os.environ.get("DEEPSEEK_API_KEY") or cfg.get("deepseek_api_key", "")
        self.base_url = (os.environ.get("DEEPSEEK_BASE_URL") or cfg.get("base_url", "https://api.deepseek.com")).rstrip("/")
        self.model = os.environ.get("DEEPSEEK_MODEL") or cfg.get("model", "deepseek-flash")
        self.conversation_list = conversation_list if conversation_list is not None else []
        self.continuous_talking = continuous_talking

        if not self.api_key or self.api_key.startswith("sk-REPLACE"):
            logging.warning(
                "DeepSeek API key is empty or a placeholder. "
                "Please set 'deepseek_api_key' in conf/config.json."
            )

    def show_conversation(self, msg_list):
        for msg in msg_list:
            if msg['role'] == 'user':
                print(f"USER: {msg['content']}\n")
            else:
                print(f"ASSISTANT: {msg['content']}\n")

    def _request_once(self, messages: List[Dict], model: str, max_tokens: int,
                      temperature: float):
        url = self.base_url + "/chat/completions"
        payload = {
            "model": model,
            "messages": messages,
            "max_tokens": max_tokens,
            "temperature": temperature,
            "stream": False,
        }
        data = json.dumps(payload).encode("utf-8")
        req = urllib.request.Request(url, data=data, method="POST")
        req.add_header("Content-Type", "application/json")
        req.add_header("Authorization", "Bearer " + self.api_key)

        with urllib.request.urlopen(req, timeout=600) as resp:
            body = resp.read().decode("utf-8")

        obj = json.loads(body)
        content = ""
        if obj.get("choices"):
            msg = obj["choices"][0].get("message") or {}
            content = msg.get("content") or ""
        usage = (obj.get("usage") or {}).get("total_tokens", 0)
        return content, usage

    def _call_with_retry(self, messages: List[Dict], model: str, max_tokens: int,
                         temperature: float):
        last_err = None
        for i in range(3):
            try:
                return self._request_once(messages, model, max_tokens, temperature)
            except urllib.error.HTTPError as e:
                last_err = e
                wait = (i + 1) * 10
                logging.warning(
                    "HTTP error %s, waiting %ss before retry",
                    getattr(e, 'code', '?'), wait)
            except Exception as e:
                last_err = e
                wait = (i + 1) * 2
                logging.warning("Request error %s, waiting %ss before retry", e, wait)
            if i < 2:
                time.sleep(wait)
        raise last_err

    def get_respone(self, prompt, model="deepseek-flash", maxTokens=2048,
                    temperature_arg=0.7, stream_out=True, stop_str=None,
                    n_choices=1):
        if not model:
            model = self.model

        # Build the message list for this query without mutating the stored
        # conversation, so that each of the n_choices samples is independent.
        messages = list(self.conversation_list) + [{"role": "user", "content": prompt}]

        full_reply_content_list = []
        total_tokens = 0
        logging.info("LLM querying ...\n")
        for _ in range(n_choices):
            content, usage = self._call_with_retry(messages, model, maxTokens,
                                                   temperature_arg)
            full_reply_content_list.append(content)
            total_tokens += usage
            print(f"ASSISTANT: {content}\n")

        best_reply_content = find_best_reply_content(full_reply_content_list)

        # record the conversation (kept for API compatibility with the original)
        self.conversation_list.append({"role": "user", "content": prompt})
        if self.continuous_talking:
            self.conversation_list.append({"role": "assistant", "content": best_reply_content})

        return full_reply_content_list, total_tokens
