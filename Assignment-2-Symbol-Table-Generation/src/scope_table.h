#include "symbol_info.h"

class scope_table
{
private:
    int bucket_count;
    int unique_id;
    scope_table *parent_scope;
    vector<list<symbol_info *>> table;

    int hash_function(string name)
    {
        int hash = 0;
        for(char c : name)
            hash += (int)c;
        return hash % bucket_count;
    }

public:
    scope_table() : bucket_count(0), unique_id(0), parent_scope(NULL) {}

    scope_table(int bucket_count, int unique_id, scope_table *parent_scope)
    {
        this->bucket_count = bucket_count;
        this->unique_id = unique_id;
        this->parent_scope = parent_scope;
        table.resize(bucket_count);
    }

    scope_table *get_parent_scope()
    {
        return parent_scope;
    }

    int get_unique_id()
    {
        return unique_id;
    }

    symbol_info *lookup_in_scope(symbol_info* symbol)
    {
        int idx = hash_function(symbol->get_name());
        for(symbol_info* si : table[idx])
        {
            if(si->get_name() == symbol->get_name())
                return si;
        }
        return NULL;
    }

    bool insert_in_scope(symbol_info* symbol)
    {
        // Check if already exists in this scope
        if(lookup_in_scope(symbol) != NULL)
            return false;
        int idx = hash_function(symbol->get_name());
        table[idx].push_back(symbol);
        return true;
    }

    bool delete_from_scope(symbol_info* symbol)
    {
        int idx = hash_function(symbol->get_name());
        for(auto it = table[idx].begin(); it != table[idx].end(); ++it)
        {
            if((*it)->get_name() == symbol->get_name())
            {
                table[idx].erase(it);
                return true;
            }
        }
        return false;
    }

    void print_scope_table(ofstream& outlog)
    {
        outlog << "ScopeTable # " << unique_id << endl;
        string last_kind = "";

        for(int i = 0; i < bucket_count; i++)
        {
            if(!table[i].empty())
            {
                outlog << i << " --> " << endl;
                for(symbol_info* si : table[i])
                {
                    outlog << "< " << si->get_name() << " : ID >" << endl;

                    string kind = si->get_symbol_kind();
                    last_kind = kind;
                    if(kind == "variable")
                    {
                        outlog << "Variable" << endl;
                        outlog << "Type: " << si->get_data_type() << endl << endl;
                    }
                    else if(kind == "array")
                    {
                        outlog << "Array" << endl;
                        outlog << "Type: " << si->get_data_type() << endl;
                        outlog << "Size: " << si->get_array_size() << endl << endl;
                    }
                    else if(kind == "function")
                    {
                        outlog << "Function Definition" << endl;
                        outlog << "Return Type: " << si->get_data_type() << endl;
                        outlog << "Number of Parameters: " << si->get_param_count() << endl;
                        outlog << "Parameter Details: " << si->get_param_details() << endl;
                    }
                }
            }
        }
        if(last_kind == "function")
        {
            outlog << endl;
        }
    }

    ~scope_table()
    {
        // Symbol_info objects are managed by the .y file, not deleted here
        // to avoid double-free issues.
    }

    // you can add more methods if you need
};
