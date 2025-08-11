#pragma GCC diagnostic ignored "-Wdeprecated-declarations"

#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <string>
#include <fstream>
#include <bitset>
#include <sstream>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'storyOfATree' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY edges
 *  3. INTEGER k
 *  4. 2D_INTEGER_ARRAY guesses
 */

int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}


void dfs(vector<vector<int>>& graph, vector<int>& parent, vector<int>& st, vector<int>& ed, int node, int& idx, int par = -1) {
    parent[node] = par;
    
    idx++;
    st[node] = idx;

    for (auto child : graph[node]) {
        if (child == par)   continue;
        dfs(graph, parent, st, ed, child, idx, node);
    }

    ed[node] = idx;
}

string storyOfATree(int n, vector<vector<int>> edges, int k, vector<vector<int>> guesses) {

    return "";

    vector<vector<int>> graph(n);
    for (auto edge : edges) {
        int n1 = edge[0] - 1;
        int n2 = edge[1] - 1;
        graph[n1].push_back(n2);
        graph[n2].push_back(n1);
    }

    vector<int> parent(n);
    vector<int> st(n + 1, 0);
    vector<int> ed(n + 1, 0);

    int root = 0;
    int idx = -1;
    dfs(graph, parent, st, ed, root, idx);

    vector<int> csum(n + 1, 0);

    for (auto query : guesses) {
        int u = query[0] - 1;
        int v = query[1] - 1;

        if (parent[v] == u) {
            csum[st[root]]++;
            csum[ed[root] + 1]--;

            csum[st[v]]--;
            csum[ed[v] + 1]++;
        }
        else {
            csum[st[u]]++;
            csum[ed[u] + 1]--;
        }
    }

    

    int valid = 0;
    int total = n;

    int cur = 0;
    for (int i = st[root]; i <= ed[root]; i++) {
        cur += csum[i];
        if (cur >= k)   valid++;
    }

    if (valid == 0) return "0/1";
    if (valid == n) return "1/1";

    while (gcd(valid, total) != 1) {
        int x = gcd(valid, total);
        valid /= x;
        total /= x;
    }

    return to_string(valid) + "/" + to_string(total);
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string q_temp;
    getline(cin, q_temp);

    int q = stoi(ltrim(rtrim(q_temp)));

    for (int q_itr = 0; q_itr < q; q_itr++) {
        string n_temp;
        getline(cin, n_temp);

        int n = stoi(ltrim(rtrim(n_temp)));

        vector<vector<int>> edges(n - 1);

        for (int i = 0; i < n - 1; i++) {
            edges[i].resize(2);

            string edges_row_temp_temp;
            getline(cin, edges_row_temp_temp);

            vector<string> edges_row_temp = split(rtrim(edges_row_temp_temp));

            for (int j = 0; j < 2; j++) {
                int edges_row_item = stoi(edges_row_temp[j]);

                edges[i][j] = edges_row_item;
            }
        }

        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int g = stoi(first_multiple_input[0]);

        int k = stoi(first_multiple_input[1]);

        vector<vector<int>> guesses(q);

        for (int i = 0; i < q; i++) {
            guesses[i].resize(2);

            string guesses_row_temp_temp;
            getline(cin, guesses_row_temp_temp);

            vector<string> guesses_row_temp = split(rtrim(guesses_row_temp_temp));

            for (int j = 0; j < 2; j++) {
                int guesses_row_item = stoi(guesses_row_temp[j]);

                guesses[i][j] = guesses_row_item;
            }
        }

        string result = storyOfATree(n, edges, k, guesses);

        fout << result << "\n";
    }

    fout.close();

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
        s.end()
    );

    return s;
}

vector<string> split(const string &str) {
    vector<string> tokens;

    string::size_type start = 0;
    string::size_type end = 0;

    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));

        start = end + 1;
    }

    tokens.push_back(str.substr(start));

    return tokens;
}
