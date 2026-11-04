//
// Created by fedor on 14/10/2026.
//

#ifndef PROBREACH_SYMBOL_TABLE_H
#define PROBREACH_SYMBOL_TABLE_H

#include <map>
#include <string>
#include "symbol.h"
#include "decl.h"
#include "ast.h"

class symbol_tablet
{
private:
  std::map<symbolt, declt*> sym_table;

public:
  symbol_tablet() 
  {
  }

  bool insert(const symbolt& sym, declt* decl)
  {
    return sym_table.emplace(sym, decl).second;
  }

  const declt* lookup(const symbolt &sym) const
  {
    auto it = sym_table.find(sym);
    return (it == sym_table.end()) ? nullptr : it->second;
  }
  
  using iterator = std::map<symbolt, declt*>::iterator;
  using const_iterator = std::map<symbolt, declt*>::const_iterator;

  iterator begin() { return sym_table.begin(); }
  iterator end() { return sym_table.end(); }

  const_iterator begin() const { return sym_table.begin(); }
  const_iterator end() const { return sym_table.end(); }

  const_iterator cbegin() const { return sym_table.cbegin(); }
  const_iterator cend() const { return sym_table.cend(); }
  
  void print(std::ostream &out) const
  {
    out << "----------------------------------------\n";
    out << "   Name   |   Type   |   Declaration   \n";
    out << "----------------------------------------\n";
    for (auto it = sym_table.cbegin(); it != sym_table.cend(); ++it)
    {
      out << "   " << it->first << "   |   " 
        << it->second->get_type() << "   |   ";
      if(auto mode_decl = dynamic_cast<modet*>(it->second))
      {
        out << "{ mode " << mode_decl->get_symbol() << "; ... }\n";
      }
      else
      {
        out << *(it->second) << "\n";
      }
    }
    out << "----------------------------------------\n";
  }

  friend std::ostream &operator<<(std::ostream &os, const symbol_tablet &e)
  {
    e.print(os);
    return os;
  }
};

#endif // PROBREACH_SYMBOL_TABLE_H
