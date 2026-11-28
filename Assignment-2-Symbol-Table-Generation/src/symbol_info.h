#include<bits/stdc++.h>
using namespace std;

class symbol_info
{
private:
    string name;
    string type;

    // "variable", "array", "function"
    string symbol_kind;
    // for variables/arrays: int/float/void/char; for functions: return type
    string data_type;
    // for arrays
    int array_size;
    // for functions
    int param_count;
    string param_details; // e.g., "int a, float b"
    vector<string> param_types; // e.g., {"int", "float"}

public:
    symbol_info(string name, string type)
    {
        this->name = name;
        this->type = type;
        this->symbol_kind = "";
        this->data_type = "";
        this->array_size = 0;
        this->param_count = 0;
        this->param_details = "";
    }
    string get_name()
    {
        return name;
    }
    string getname() { return name; }  // alias used in .y file
    string get_type()
    {
        return type;
    }
    void set_name(string name)
    {
        this->name = name;
    }
    void set_type(string type)
    {
        this->type = type;
    }

    // symbol_kind
    string get_symbol_kind() { return symbol_kind; }
    void set_symbol_kind(string k) { symbol_kind = k; }

    // data_type (for variables/arrays = type; for functions = return type)
    string get_data_type() { return data_type; }
    void set_data_type(string dt) { data_type = dt; }

    // array_size
    int get_array_size() { return array_size; }
    void set_array_size(int sz) { array_size = sz; }

    // param_count
    int get_param_count() { return param_count; }
    void set_param_count(int pc) { param_count = pc; }

    // param_details (display string)
    string get_param_details() { return param_details; }
    void set_param_details(string pd) { param_details = pd; }

    // param_types (for type checking)
    vector<string>& get_param_types() { return param_types; }
    void add_param_type(string pt) { param_types.push_back(pt); }
    void set_param_types(vector<string> pts) { param_types = pts; }

    ~symbol_info()
    {
        // nothing to explicitly deallocate (vectors handle themselves)
    }
};
