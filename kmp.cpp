#include <iostream>
#include <vector>

using namespace std;

vector<int> constructLps(string s) {
  int n = s.size();

  vector<int> lps(n, 0);

  int len = 0;
  int i = 1;

  while (i < n) {
    if (s[i] == s[len]) {
      len++;
      lps[i] = len;
      i++;
    }
    else {
      if (len != 0) {
        len = lps[len - 1];
      }
      else {
        lps[i] = 0;
        i++;
      }
    }
  }

  return lps;
}

void search(string s, string pat) {
  vector<int> lps = constructLps(pat);
  for (int i = 0; i < pat.size(); i++) {
    cout << pat[i] << " ";
  }
  cout << endl;
  for (int i = 0; i < lps.size(); i++) {
    cout << lps[i] << " ";
  }
  cout << endl;

  vector<int> res;

  for (int i = 0, j = 0; i < s.size();) {
    if (s[i] == pat[j]) {
      i++;
      j++;
    }
    else {
      if (j != 0) {
        j = lps[j - 1];
      }
      else {
        i++;
      }
    }

    if (j == pat.size()) {
      res.push_back(i - pat.size());
      j = lps[j - 1];
    }

  }

  for (int i = 0; i < res.size(); i++) {
    cout << res[i] << " ";
  }
  cout << endl;
}

int main()
{
  string s = "aabaacaadaabaaba";
  string pattern = "aaba";
  search(s, pattern);
}

/**
 * 
 * a b a b c a b c a b a b a b d
 *         i
 * 
 * 0 0 1 2 0
 * a b a b d
 *         j
 */