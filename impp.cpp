#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>

std::string trim(const std::string& s) {
  size_t a = s.find_first_not_of(" \t\r\n");
  if (a == std::string::npos) return "";
  size_t b = s.find_last_not_of(" \t\r\n");
  return s.substr(a, b - a + 1);
}

bool startsWith(const std::string& s, const std::string& p) {
  return s.rfind(p, 0) == 0;
}

std::string toCType(const std::string& t) {
  std::string tt = trim(t);
  if (tt == "string") return "std::string";
  if (tt == "int") return "int";
  if (tt == "bool") return "bool";
  if (startsWith(tt, "List<")) {
    std::string inner = tt.substr(5, tt.size() - 6);
    return "std::vector<" + toCType(inner) + ">";
  }
  if (startsWith(tt, "Dict<")) {
    std::string inner = tt.substr(5, tt.size() - 6);
    size_t comma = inner.find(",");
    std::string k = trim(inner.substr(0, comma));
    std::string v = trim(inner.substr(comma + 1));
    return "std::map<" + toCType(k) + ", " + toCType(v) + ">";
  }
  return tt;
}

std::string convertParams(const std::string& p) {
  if (trim(p).empty()) return "";
  std::string out = "";
  size_t start = 0;
  while (true) {
    size_t comma = p.find(",", start);
    std::string one = trim(p.substr(start, comma == std::string::npos ? std::string::npos : comma - start));
    size_t colon = one.find(":");
    std::string name = trim(one.substr(0, colon));
    std::string type = trim(one.substr(colon + 1));
    if (!out.empty()) out += ", ";
    out += toCType(type) + " " + name;
    if (comma == std::string::npos) break;
    start = comma + 1;
  }
  return out;
}

std::string convertRuntime(std::string s) {
  std::string out = s;
  while (true) {
    size_t p = out.find("file.");
    if (p == std::string::npos) break;
    out.replace(p, 5, "impp_file_");
  }
  while (true) {
    size_t p = out.find("str.");
    if (p == std::string::npos) break;
    out.replace(p, 4, "impp_str_");
  }
  while (true) {
    size_t p = out.find("sys.");
    if (p == std::string::npos) break;
    out.replace(p, 4, "impp_sys_");
  }
  return out;
}

std::string convertVal(const std::string& v) {
  std::string val = trim(v);
  return convertRuntime(val);
}

int main(int argc, char** argv) {
  std::string in = "notes.c$";
  if (argc > 1) in = argv[1];
  std::ifstream fin(in);
  if (!fin) {
    std::cout << "File not found: " << in << std::endl;
    return 1;
  }
  std::ofstream out("out.cpp");
  out << "#include \"runtime.h\"\n";
  std::string line;
  while (std::getline(fin, line)) {
    std::string t = trim(line);
    if (t.empty()) continue;
    if (startsWith(t, "fn ")) {
      size_t paren = t.find("(");
      std::string name = trim(t.substr(3, paren - 3));
      size_t parenEnd = t.find(")");
      std::string params = t.substr(paren + 1, parenEnd - paren - 1);
      std::string ret = "int";
      size_t arrow = t.find("->");
      if (arrow != std::string::npos) {
        size_t brace = t.find("{", arrow);
        ret = trim(t.substr(arrow + 2, brace - arrow - 2));
      }
      if (name == "main") out << "int main() {\n";
      else out << toCType(ret) << " " << name << "(" << convertParams(params) << ") {\n";
      continue;
    }
    if (t == "}") { out << "}\n"; continue; }
    if (startsWith(t, "let ")) {
      std::string rest = t.substr(4);
      size_t colon = rest.find(":");
      size_t eq = rest.find("=");
      std::string name = trim(rest.substr(0, colon));
      std::string type = trim(rest.substr(colon + 1, eq - colon - 1));
      std::string val = trim(rest.substr(eq + 1));
      if (startsWith(val, "[")) val = "{" + val.substr(1, val.size() - 2) + "}";
      val = convertVal(val);
      out << toCType(type) << " " << name << " = " << val << ";\n";
      continue;
    }
    if (startsWith(t, "print(")) {
      size_t a = t.find("(");
      size_t b = t.rfind(")");
      std::string inner = t.substr(a + 1, b - a - 1);
      out << "std::cout << " << convertVal(inner) << " << std::endl;\n";
      continue;
    }
    if (startsWith(t, "if ")) {
      size_t brace = t.find("{");
      std::string cond = trim(t.substr(3, brace - 3));
      out << "if (" << convertRuntime(cond) << ") {\n";
      continue;
    }
    if (startsWith(t, "else")) { out << "else {\n"; continue; }
    if (startsWith(t, "while ")) {
      size_t brace = t.find("{");
      std::string cond = trim(t.substr(6, brace - 6));
      out << "while (" << convertRuntime(cond) << ") {\n";
      continue;
    }
    if (startsWith(t, "for ")) {
      std::string rest = trim(t.substr(4));
      size_t inPos = rest.find(" in ");
      std::string var = trim(rest.substr(0, inPos));
      size_t brace = rest.find("{");
      std::string coll = trim(rest.substr(inPos + 4, brace - inPos - 4));
      out << "for (auto " << var << " : " << convertRuntime(coll) << ") {\n";
      continue;
    }
    if (startsWith(t, "return ")) {
      std::string val = trim(t.substr(7));
      out << "return " << convertVal(val) << ";\n";
      continue;
    }
    if (startsWith(t, "file.")) {
      out << convertRuntime(t) << ";\n";
      continue;
    }
    if (t.find("=") != std::string::npos) {
      out << convertRuntime(t) << ";\n";
      continue;
    }
    out << convertRuntime(t) << "\n";
  }
  out.close();
  std::string cmd = "clang++ -std=c++20 out.cpp -o out && ./out";
  return std::system(cmd.c_str());
}
