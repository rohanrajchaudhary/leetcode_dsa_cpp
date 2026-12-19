class Solution {
public:
    bool hasMatch(string s, string p) {
        int star = p.find('*');

        string left = p.substr(0, star);
        string right = p.substr(star + 1);

        size_t pos = s.find(left);

        if (pos == string::npos)
            return false;

        return s.find(right, pos + left.size()) != string::npos;
    }
};