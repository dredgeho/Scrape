#pragma once
#ifndef HTML_PARSER_H
#define HTML_PARSER_H

#include <iostream>
#include <fstream>
#include <string>
#include <curl/curl.h> // Include this for libcurl

// Function to fetch and parse an HTML page into a text file.
void fetchAndParseHtml(const std::string& url, const std::string& filename);

#endif