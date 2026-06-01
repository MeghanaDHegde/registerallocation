#include <bits/stdc++.h>
using namespace std;

// ================= DATA STRUCT =================
struct Instruction {
    int lineno;
    string raw;
    string op;
    string def;
    vector<string> use;

    set<string> live_in;
    set<string> live_out;
};

// ================= HELPERS =================
string stripComma(string s) {
    if (!s.empty() && s.back() == ',')
        s.pop_back();
    return s;
}

bool isSSA(const string& t) {
    return t.size() > 1 && t[0] == '%';
}

string cleanToken(string s) {
    s = stripComma(s);

    while (!s.empty() &&
          (s.back() == ')' || s.back() == '('))
        s.pop_back();

    return s;
}

// ================= PARSER =================
Instruction parseLine(const string& line, int lineno) {

    Instruction inst;
    inst.lineno = lineno;
    inst.raw = line;

    istringstream ss(line);

    vector<string> tokens;
    string t;

    while (ss >> t)
        tokens.push_back(t);

    if (tokens.empty())
        return inst;

    // Example:
    // %7 = add nsw i32 %6, %5

    if (tokens.size() >= 3 &&
        isSSA(tokens[0]) &&
        tokens[1] == "=") {

        inst.def = cleanToken(tokens[0]);

        // Find operation
        for (auto &tok : tokens) {
            if (tok == "add" ||
                tok == "sub" ||
                tok == "mul" ||
                tok == "sdiv") {

                inst.op = tok;
                break;
            }
        }

        // Extract used SSA variables
        for (int i = 2; i < tokens.size(); i++) {

            string ct = cleanToken(tokens[i]);

            if (isSSA(ct) && ct != inst.def)
                inst.use.push_back(ct);
        }
    }

    return inst;
}

// ================= LIVENESS ANALYSIS =================
void livenessAnalysis(vector<Instruction>& instrs) {

    bool changed;

    do {
        changed = false;

        for (int i = instrs.size() - 1; i >= 0; i--) {

            auto old_in = instrs[i].live_in;
            auto old_out = instrs[i].live_out;

            // LIVE-OUT = next LIVE-IN
            instrs[i].live_out.clear();

            if (i + 1 < instrs.size())
                instrs[i].live_out =
                    instrs[i + 1].live_in;

            // LIVE-IN = USE U (LIVE-OUT - DEF)

            set<string> temp = instrs[i].live_out;

            if (!instrs[i].def.empty())
                temp.erase(instrs[i].def);

            instrs[i].live_in.clear();

            for (auto &u : instrs[i].use)
                instrs[i].live_in.insert(u);

            instrs[i].live_in.insert(
                temp.begin(),
                temp.end()
            );

            if (old_in != instrs[i].live_in ||
                old_out != instrs[i].live_out)
                changed = true;
        }

    } while (changed);
}

// ================= INTERFERENCE GRAPH =================
map<string, set<string>>
buildGraph(vector<Instruction>& instrs) {

    map<string, set<string>> graph;

    // Create nodes
    for (auto &inst : instrs) {

        if (!inst.def.empty())
            graph[inst.def];

        for (auto &u : inst.use)
            graph[u];
    }

    // DEF interferes with LIVE-OUT
    for (auto &inst : instrs) {

        if (inst.def.empty())
            continue;

        for (auto &v : inst.live_out) {

            if (v != inst.def) {

                graph[inst.def].insert(v);
                graph[v].insert(inst.def);
            }
        }
    }

    // LIVE-IN interference
    for (auto &inst : instrs) {

        vector<string> live(
            inst.live_in.begin(),
            inst.live_in.end()
        );

        for (int i = 0; i < live.size(); i++) {

            for (int j = i + 1;
                 j < live.size();
                 j++) {

                graph[live[i]].insert(live[j]);
                graph[live[j]].insert(live[i]);
            }
        }
    }

    return graph;
}

// ================= GRAPH COLORING =================
struct Result {

    map<string, int> color;
    bool spill = false;
};

Result colorGraph(
    map<string, set<string>> graph,
    int k
) {

    Result res;

    stack<string> stk;

    auto g = graph;

    // Simplification phase
    while (!g.empty()) {

        string chosen = "";

        for (auto &p : g) {

            if ((int)p.second.size() < k) {

                chosen = p.first;
                break;
            }
        }

        // Potential spill candidate
        if (chosen == "") {

            int maxDeg = -1;

            for (auto &p : g) {

                if ((int)p.second.size() > maxDeg) {

                    maxDeg = p.second.size();
                    chosen = p.first;
                }
            }
        }

        stk.push(chosen);

        for (auto &n : g[chosen]) {

            if (g.count(n))
                g[n].erase(chosen);
        }

        g.erase(chosen);
    }

    // Select phase
    while (!stk.empty()) {

        string node = stk.top();
        stk.pop();

        set<int> used;

        for (auto &n : graph[node]) {

            if (res.color.count(n) &&
                res.color[n] != -1)
                used.insert(res.color[n]);
        }

        int c = 0;

        while (used.count(c))
            c++;

        if (c >= k) {

            res.color[node] = -1;
            res.spill = true;
        }
        else {

            res.color[node] = c;
        }
    }

    return res;
}

// ================= PRINT PARSED =================
void printInstructions(
    vector<Instruction>& instrs
) {

    cout << "\n===== PARSED INSTRUCTIONS =====\n";

    for (auto &inst : instrs) {

        cout << "\nLine " << inst.lineno << endl;

        cout << "RAW : "
             << inst.raw << endl;

        cout << "OP  : "
             << inst.op << endl;

        cout << "DEF : "
             << inst.def << endl;

        cout << "USE : ";

        for (auto &u : inst.use)
            cout << u << " ";

        cout << endl;
    }
}

// ================= PRINT LIVENESS =================
void printLiveness(
    vector<Instruction>& instrs
) {

    cout << "\n===== LIVENESS ANALYSIS =====\n";

    for (auto &inst : instrs) {

        cout << "\nInstruction:\n"
             << inst.raw << endl;

        cout << "LIVE-IN : ";

        for (auto &v : inst.live_in)
            cout << v << " ";

        cout << "\nLIVE-OUT: ";

        for (auto &v : inst.live_out)
            cout << v << " ";

        cout << endl;
    }
}

// ================= PRINT GRAPH =================
void printGraph(
    map<string, set<string>>& graph
) {

    cout << "\n===== INTERFERENCE GRAPH =====\n";

    for (auto &p : graph) {

        cout << p.first << " : ";

        for (auto &v : p.second)
            cout << v << " ";

        cout << endl;
    }
}

// ================= PRINT RESULT =================
void printResult(Result& res) {

    cout << "\n===== REGISTER ALLOCATION =====\n";

    for (auto &p : res.color) {

        if (p.second == -1)
            cout << p.first
                 << " -> SPILL\n";

        else
            cout << p.first
                 << " -> R"
                 << p.second
                 << endl;
    }

    if (res.spill)
        cout << "\nSPILL REQUIRED\n";

    else
        cout << "\nNO SPILL\n";
}

// ================= DOT FILE =================
void writeDOT(
    map<string, set<string>>& graph,
    map<string,int>& color
) {

    ofstream f("graph.dot");

    vector<string> palette = {
        "#e74c3c",
        "#3498db",
        "#2ecc71",
        "#f39c12",
        "#9b59b6",
        "#1abc9c",
        "#e67e22",
        "#34495e"
    };

    f << "graph G {\n";
    f << "node [style=filled];\n";

    for (auto &p : graph) {

        string node = p.first;

        string label = node;

        string fill = "#cccccc";

        if (color.count(node)) {

            if (color[node] == -1) {

                label += "\\nSPILL";
                fill = "#ff6b6b";
            }

            else {

                label += "\\nR"
                      + to_string(color[node]);

                fill =
                    palette[
                        color[node]
                        % palette.size()
                    ];
            }
        }

        f << "\""
          << node
          << "\" "
          << "[label=\""
          << label
          << "\", fillcolor=\""
          << fill
          << "\"];\n";
    }

    set<pair<string,string>> done;

    for (auto &p : graph) {

        for (auto &v : p.second) {

            auto e =
                make_pair(
                    min(p.first, v),
                    max(p.first, v)
                );

            if (!done.count(e)) {

                f << "\""
                  << e.first
                  << "\" -- \""
                  << e.second
                  << "\";\n";

                done.insert(e);
            }
        }
    }

    f << "}\n";

    f.close();
}

// ================= MAIN =================
int main(int argc, char* argv[]) {

    string file = "input.ll";

    if (argc > 1)
        file = argv[1];

    int k = 4;

    if (argc > 2)
        k = stoi(argv[2]);

    ifstream fin(file);

    if (!fin) {

        cout << "File not found\n";
        return 0;
    }

    vector<Instruction> instrs;

    string line;

    int ln = 0;

    while (getline(fin, line)) {

        if (line.empty() ||
            line[0] == ';')
            continue;

        // Process only useful LLVM instructions

        if (line.find(" add ") != string::npos ||
            line.find(" sub ") != string::npos ||
            line.find(" mul ") != string::npos ||
            line.find(" sdiv ") != string::npos ||
            line.find(" load ") != string::npos) {

            Instruction inst =
                parseLine(line, ln++);

            if (!inst.raw.empty())
                instrs.push_back(inst);
        }
    }

    printInstructions(instrs);

    livenessAnalysis(instrs);

    printLiveness(instrs);

    auto graph = buildGraph(instrs);

    printGraph(graph);

    auto res = colorGraph(graph, k);

    printResult(res);

    writeDOT(graph, res.color);

    cout << "\nGraph saved as graph.dot\n";
    cout << "Generate image using:\n";
    cout << "dot -Tpng graph.dot -o graph.png\n";

    return 0;
}