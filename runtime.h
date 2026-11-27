#pragma once
#include <string>
#include <vector>
#include <map>
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdlib>

// file
inline void impp_file_write(std::string path, std::string content) {
  std::ofstream f(path);
  f << content;
}
inline void impp_file_append(std::string path, std::string content) {
  std::ofstream f(path, std::ios::app);
  f << content << "\n";
}
inline std::string impp_file_read(std::string path) {
  std::ifstream f(path);
  if (!f) return "";
  std::stringstream ss;
  ss << f.rdbuf();
  return ss.str();
}
inline int impp_file_lines(std::string path) {
  std::ifstream f(path);
  if (!f) return 0;
  std::string line;
  int n = 0;
  while (std::getline(f, line)) n++;
  return n;
}
inline std::string impp_file_line(std::string path, int idx) {
  std::ifstream f(path);
  if (!f) return "";
  std::string line;
  int i = 0;
  while (std::getline(f, line)) {
    if (i == idx) return line;
    i++;
  }
  return "";
}
inline bool impp_file_exists(std::string path) {
  std::ifstream f(path);
  return f.good();
}
inline void impp_file_remove(std::string path) {
  std::remove(path.c_str());
}

// str
inline std::string impp_str_trim(std::string s) {
  size_t a = s.find_first_not_of(" \t\r\n");
  if (a == std::string::npos) return "";
  size_t b = s.find_last_not_of(" \t\r\n");
  return s.substr(a, b - a + 1);
}
inline bool impp_str_startsWith(std::string s, std::string p) {
  return s.rfind(p, 0) == 0;
}
inline std::string impp_str_substr(std::string s, int start, int len) {
  if (start < 0) start = 0;
  if (start >= (int)s.size()) return "";
  if (len < 0) return s.substr(start);
  return s.substr(start, len);
}
inline int impp_str_len(std::string s) {
  return (int)s.size();
}
inline int impp_str_find(std::string s, std::string p) {
  size_t pos = s.find(p);
  if (pos == std::string::npos) return -1;
  return (int)pos;
}
inline std::string impp_str_upper(std::string s) {
  for (auto &c : s) c = std::toupper((unsigned char)c);
  return s;
}
inline std::string impp_str_lower(std::string s) {
  for (auto &c : s) c = std::tolower((unsigned char)c);
  return s;
}
inline bool impp_str_contains(std::string s, std::string p) {
  return s.find(p) != std::string::npos;
}
inline std::vector<std::string> impp_str_split(std::string s, std::string delim) {
  std::vector<std::string> out;
  if (delim.empty()) {
    out.push_back(s);
    return out;
  }
  size_t start = 0;
  size_t pos = s.find(delim);
  while (pos != std::string::npos) {
    out.push_back(s.substr(start, pos - start));
    start = pos + delim.size();
    pos = s.find(delim, start);
  }
  out.push_back(s.substr(start));
  return out;
}
inline std::string impp_str_replace(std::string s, std::string from, std::string to) {
  if (from.empty()) return s;
  size_t pos = 0;
  while ((pos = s.find(from, pos)) != std::string::npos) {
    s.replace(pos, from.size(), to);
    pos += to.size();
  }
  return s;
}

// sys
inline int impp_sys_time() {
  return (int)std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
}

inline int impp_sys_exec(std::string cmd) {
  return std::system(cmd.c_str());
}
