#include <functional>
#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <array>
#include <cstdint>
#include <stdexcept>
#include <iterator>
using namespace std;
using Byte = unsigned char;
using Bytes = vector<Byte>;
using Counts = array<uint32_t, 256>;
constexpr size_t limit = 16 * 1024 * 1024;
struct Node { int symbol, left, right; };
struct Tree {
    vector<Node> nodes;
    int root = -1;
    array<string, 256> code;
    void visit(int i, string path) {
        auto n = nodes[i];
        if (n.symbol >= 0) {
            code[n.symbol] = path.empty() ? "0" : path;
            return;
        }
        visit(n.left, path + "0");
        visit(n.right, path + "1");
    }
    Tree(const Counts& freq) {
        using Item = pair<uint32_t, int>;
        priority_queue<Item, vector<Item>, greater<Item>> q;
        for (int s = 0; s < 256; ++s) if (freq[s]) {
            q.push({freq[s], int(nodes.size())});
            nodes.push_back({s, -1, -1});
        }
        while (q.size() > 1) {
            auto a = q.top(); q.pop();
            auto b = q.top(); q.pop();
            q.push({a.first + b.first, int(nodes.size())});
            nodes.push_back({-1, a.second, b.second});
        }
        if (!q.empty()) {
            root = q.top().second;
            visit(root, "");
        }
    }
};

Bytes pack(const Bytes& raw) {
    if (raw.size() > limit) throw runtime_error("too large");
    Counts freq{};
    for (Byte b : raw) ++freq[b];
    Tree t(freq);
    Bytes out{'H','F','0','1'};
    for (auto count : freq)
        for (int j = 0; j < 4; ++j)
            out.push_back(Byte(count >> (8*j)));
    int bits = 0;
    for (Byte b : raw) for (char c : t.code[b]) {
        if (bits == 0) out.push_back(0);
        if (c == '1') out.back() |= 1 << (7-bits);
        bits = (bits + 1) % 8;
    }
    return out;
}

Bytes unpack(const Bytes& data) {
    if (data.size() < 1028 ||
        string(data.begin(), data.begin()+4) != "HF01")
        throw runtime_error("invalid header");
    size_t pos = 4;
    Counts freq{};
    uint64_t total = 0;
    for (auto& count : freq) {
        for (int j = 0; j < 4; ++j)
            count |= uint32_t(data[pos++]) << (8*j);
        total += count;
    }
    if (total > limit) throw runtime_error("size limit");
    Tree t(freq);
    Bytes raw;
    int cur = t.root;
    size_t bit = 0;
    while (raw.size() < total) {
        if (pos + bit/8 >= data.size())
            throw runtime_error("short payload");
        bool one = data[pos + bit/8] & (128 >> (bit%8));
        ++bit;
        auto n = t.nodes[cur];
        if (n.symbol < 0) cur = one ? n.right : n.left;
        else if (one) throw runtime_error("bad single code");
        int s = t.nodes[cur].symbol;
        if (s >= 0) {
            if (!freq[s]) throw runtime_error("bad count");
            --freq[s];
            raw.push_back(Byte(s));
            cur = t.root;
        }
    }
    if (pos + (bit+7)/8 != data.size())
        throw runtime_error("extra bytes");
    if (bit%8 && (data.back() & ((1 << (8-bit%8))-1)))
        throw runtime_error("bad padding");
    return raw;
}

int main(int argc, char** argv) try {
    if (argc != 4 || (string(argv[1]) != "c" &&
                      string(argv[1]) != "d"))
        throw runtime_error("use c or d, input, output");
    ifstream in(argv[2], ios::binary | ios::ate);
    auto size = in.tellg();
    if (size < 0 || size > streamoff(limit+1028))
        throw runtime_error("input missing or too large");
    in.seekg(0);
    Bytes data(static_cast<size_t>(size));
    if (!in.read(reinterpret_cast<char*>(data.data()), size))
        throw runtime_error("read failed");
    Bytes out = *argv[1]=='c' ? pack(data) : unpack(data);
    ofstream file(argv[3], ios::binary);
    file.write(reinterpret_cast<const char*>(out.data()), out.size());
    file.close();
    if (!file) throw runtime_error("write failed");
    cout << data.size() << " -> " << out.size() << '\n';
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
