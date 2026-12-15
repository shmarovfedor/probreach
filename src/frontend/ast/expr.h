//
// Created by fedor on 29/09/2026.
//

#ifndef PROBREACH_EXPR_H
#define PROBREACH_EXPR_H

#include <string>
#include <ostream>
#include <vector>
#include <memory>

#include "rvalue.h"

#include <iostream>

/// General representation of an expression
class exprt
{
public:
  virtual std::string get_type() const = 0;
  virtual ~exprt() = default;
  virtual void print(std::ostream &out) const = 0;

  friend std::ostream &operator<<(std::ostream &os, const exprt &e)
  {
    e.print(os);
    return os;
  }
};

/// Real valued expressions
class real_exprt : public exprt, public rvaluet
{
public:
  virtual ~real_exprt() = default;
  virtual std::unique_ptr<real_exprt> clone() const = 0;
};

/// Real valued terminal values
class symbol_exprt : public real_exprt
{
private:
  const std::string value;
  std::unique_ptr<symbolt> symbol;

public:
  symbol_exprt(const std::string &value) 
    : value(value), symbol(std::make_unique<symbolt>(value))
  {
  }

  symbol_exprt(const symbolt &symbol) 
    : value(symbol.get_value()), symbol(std::make_unique<symbolt>(symbol))
  {
  }

  symbol_exprt(std::unique_ptr<symbolt> symbol) 
    : value(symbol->get_value()), symbol(std::move(symbol))
  {
  }

  symbol_exprt(const symbol_exprt& other)
    : real_exprt(other),
      value(other.value),
      symbol(other.symbol ? other.symbol->clone() : nullptr)
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<symbol_exprt>(*this);
  }

  bool operator==(const symbol_exprt &other) const
  {
    return *symbol == other.get_symbol();
  }

  std::string get_type() const override
  {
    return "symbol_exprt";
  }

  const std::string &get_value() const
  {
    return symbol->get_value();
  }

  const symbolt &get_symbol() const
  {
    return *symbol;
  }

  void print(std::ostream &out) const override
  {
    out << *symbol;
  }
};

class numbert : public real_exprt
{
private:
  const std::string value;

public:
  numbert(std::string value) : value(value)
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<numbert>(*this);
  }

  bool operator==(const numbert &other) const
  {
    return value == other.value;
  }

  std::string get_type() const override
  {
    return "numbert";
  }

  const std::string &get_value() const
  {
    return value;
  }

  void print(std::ostream &out) const override
  {
    out << value;
  }
};

/// Mathematical operations
class minust : public real_exprt
{
private:
  std::unique_ptr<real_exprt> value;

public:
  minust(std::unique_ptr<real_exprt> value) : value(std::move(value))
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<minust>(value->clone());
  }

  std::string get_type() const override
  {
    return "minust";
  }

  real_exprt &get_value() const
  {
    return *value;
  }

  void print(std::ostream &out) const override
  {
    out << "( - "
        << "(" << *value << "))";
  }
};

class plust : public real_exprt
{
private:
  std::unique_ptr<real_exprt> value;

public:
  plust(std::unique_ptr<real_exprt> value) : value(std::move(value))
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<plust>(value->clone());
  }

  std::string get_type() const override
  {
    return "plust";
  }

  real_exprt &get_value() const
  {
    return *value;
  }

  void print(std::ostream &out) const override
  {
    out << "( + "
        << "(" << *value << "))";
  }
};

class addt : public real_exprt
{
private:
  std::unique_ptr<real_exprt> left;
  std::unique_ptr<real_exprt> right;

public:
  addt(std::unique_ptr<real_exprt> left, std::unique_ptr<real_exprt> right)
    : left(std::move(left)), right(std::move(right))
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<addt>(left->clone(), right->clone());
  }

  std::string get_type() const override
  {
    return "addt";
  }

  real_exprt &get_left() const
  {
    return *left;
  }

  real_exprt &get_right() const
  {
    return *right;
  }

  void print(std::ostream &out) const override
  {
    out << "(" << *left << " + " << *right << ")";
  }
};

class subt : public real_exprt
{
private:
  std::unique_ptr<real_exprt> left;
  std::unique_ptr<real_exprt> right;

public:
  subt(std::unique_ptr<real_exprt> left, std::unique_ptr<real_exprt> right)
    : left(std::move(left)), right(std::move(right))
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<subt>(left->clone(), right->clone());
  }

  std::string get_type() const override
  {
    return "subt";
  }

  real_exprt &get_left() const
  {
    return *left;
  }

  real_exprt &get_right() const
  {
    return *right;
  }

  void print(std::ostream &out) const override
  {
    out << "(" << *left << " - " << *right << ")";
  }
};

class mult : public real_exprt
{
private:
  std::unique_ptr<real_exprt> left;
  std::unique_ptr<real_exprt> right;

public:
  mult(std::unique_ptr<real_exprt> left, std::unique_ptr<real_exprt> right)
    : left(std::move(left)), right(std::move(right))
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<mult>(left->clone(), right->clone());
  }

  std::string get_type() const override
  {
    return "mult";
  }

  real_exprt &get_left() const
  {
    return *left;
  }

  real_exprt &get_right() const
  {
    return *right;
  }

  void print(std::ostream &out) const override
  {
    out << "(" << *left << " * " << *right << ")";
  }
};

class divt : public real_exprt
{
private:
  std::unique_ptr<real_exprt> left;
  std::unique_ptr<real_exprt> right;

public:
  divt(std::unique_ptr<real_exprt> left, std::unique_ptr<real_exprt> right)
    : left(std::move(left)), right(std::move(right))
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<divt>(left->clone(), right->clone());
  }

  std::string get_type() const override
  {
    return "divt";
  }

  real_exprt &get_left() const
  {
    return *left;
  }

  real_exprt &get_right() const
  {
    return *right;
  }

  void print(std::ostream &out) const override
  {
    out << "(" << *left << " / " << *right << ")";
  }
};

class powt : public real_exprt
{
private:
  std::unique_ptr<real_exprt> left;
  std::unique_ptr<real_exprt> right;

public:
  powt(std::unique_ptr<real_exprt> left, std::unique_ptr<real_exprt> right)
    : left(std::move(left)), right(std::move(right))
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<powt>(left->clone(), right->clone());
  }

  std::string get_type() const override
  {
    return "powt";
  }

  real_exprt &get_left() const
  {
    return *left;
  }

  real_exprt &get_right() const
  {
    return *right;
  }

  void print(std::ostream &out) const override
  {
    out << "(" << *left << " ^ " << *right << ")";
  }
};

/// Mathematical functions
class sqrtt : public real_exprt
{
private:
  std::unique_ptr<real_exprt> value;

public:
  sqrtt(std::unique_ptr<real_exprt> value) : value(std::move(value))
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<sqrtt>(value->clone());
  }

  std::string get_type() const override
  {
    return "sqrtt";
  }

  real_exprt &get_value() const
  {
    return *value;
  }

  void print(std::ostream &out) const override
  {
    out << "sqrt(" << *value << ")";
  }
};

class abst : public real_exprt
{
private:
  std::unique_ptr<real_exprt> value;

public:
  abst(std::unique_ptr<real_exprt> value) : value(std::move(value))
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<abst>(value->clone());
  }

  std::string get_type() const override
  {
    return "abst";
  }

  real_exprt &get_value() const
  {
    return *value;
  }

  void print(std::ostream &out) const override
  {
    out << "abs(" << *value << ")";
  }
};

class sint : public real_exprt
{
private:
  std::unique_ptr<real_exprt> value;

public:
  sint(std::unique_ptr<real_exprt> value) : value(std::move(value))
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<sint>(value->clone());
  }

  std::string get_type() const override
  {
    return "sint";
  }

  real_exprt &get_value() const
  {
    return *value;
  }

  void print(std::ostream &out) const override
  {
    out << "sin(" << *value << ")";
  }
};

class cost : public real_exprt
{
private:
  std::unique_ptr<real_exprt> value;

public:
  cost(std::unique_ptr<real_exprt> value) : value(std::move(value))
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<cost>(value->clone());
  }

  std::string get_type() const override
  {
    return "cost";
  }

  real_exprt &get_value() const
  {
    return *value;
  }

  void print(std::ostream &out) const override
  {
    out << "cos(" << *value << ")";
  }
};

class tant : public real_exprt
{
private:
  std::unique_ptr<real_exprt> value;

public:
  tant(std::unique_ptr<real_exprt> value) : value(std::move(value))
  {
  }

  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<tant>(value->clone());
  }

  std::string get_type() const override
  {
    return "tant";
  }

  real_exprt &get_value() const
  {
    return *value;
  }

  void print(std::ostream &out) const override
  {
    out << "tan(" << *value << ")";
  }
};

class asint : public real_exprt
{
private:
  std::unique_ptr<real_exprt> value;

public:
  asint(std::unique_ptr<real_exprt> value) : value(std::move(value))
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<asint>(value->clone());
  }

  std::string get_type() const override
  {
    return "asint";
  }

  real_exprt &get_value() const
  {
    return *value;
  }

  void print(std::ostream &out) const override
  {
    out << "asin(" << *value << ")";
  }
};

class acost : public real_exprt
{
private:
  std::unique_ptr<real_exprt> value;

public:
  acost(std::unique_ptr<real_exprt> value) : value(std::move(value))
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<acost>(value->clone());
  }

  std::string get_type() const override
  {
    return "acost";
  }

  real_exprt &get_value() const
  {
    return *value;
  }

  void print(std::ostream &out) const override
  {
    out << "acos(" << *value << ")";
  }
};

class atant : public real_exprt
{
private:
  std::unique_ptr<real_exprt> value;

public:
  atant(std::unique_ptr<real_exprt> value) : value(std::move(value))
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<atant>(value->clone());
  }

  std::string get_type() const override
  {
    return "atant";
  }

  real_exprt &get_value() const
  {
    return *value;
  }

  void print(std::ostream &out) const override
  {
    out << "atan(" << *value << ")";
  }
};

class expt : public real_exprt
{
private:
  std::unique_ptr<real_exprt> value;

public:
  expt(std::unique_ptr<real_exprt> value) : value(std::move(value))
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<expt>(value->clone());
  }

  std::string get_type() const override
  {
    return "expt";
  }

  real_exprt &get_value() const
  {
    return *value;
  }

  void print(std::ostream &out) const override
  {
    out << "exp(" << *value << ")";
  }
};

class logt : public real_exprt
{
private:
  std::unique_ptr<real_exprt> value;

public:
  logt(std::unique_ptr<real_exprt> value) : value(std::move(value))
  {
  }
  
  std::unique_ptr<real_exprt> clone() const override
  {
    return std::make_unique<logt>(value->clone());
  }

  std::string get_type() const override
  {
    return "logt";
  }

  real_exprt &get_value() const
  {
    return *value;
  }

  void print(std::ostream &out) const override
  {
    out << "log(" << *value << ")";
  }
};

/// Boolean valued expressions
class bool_exprt : public exprt
{
public:
  virtual ~bool_exprt() = default;
  virtual std::unique_ptr<bool_exprt> clone() const = 0;
};

/// Boolean constants
class truet : public bool_exprt
{
  std::string get_type() const override
  {
    return "truet";
  }
  
  std::unique_ptr<bool_exprt> clone() const override
  {
    return std::make_unique<truet>();
  }

  void print(std::ostream &out) const override
  {
    out << "(true)";
  }
};

class falset : public bool_exprt
{
  std::string get_type() const override
  {
    return "falset";
  }
  
  std::unique_ptr<bool_exprt> clone() const override
  {
    return std::make_unique<falset>();
  }

  void print(std::ostream &out) const override
  {
    out << "(false)";
  }
};

/// Comparison operations
class greater_thant : public bool_exprt
{
private:
  std::unique_ptr<real_exprt> left;
  std::unique_ptr<real_exprt> right;

public:
  greater_thant(
    std::unique_ptr<real_exprt> left,
    std::unique_ptr<real_exprt> right)
    : left(std::move(left)), right(std::move(right))
  {
  }
  
  std::unique_ptr<bool_exprt> clone() const override
  {
    return std::make_unique<greater_thant>(left->clone(), right->clone());
  }

  std::string get_type() const override
  {
    return "greater_thant";
  }

  real_exprt &get_left() const
  {
    return *left;
  }

  real_exprt &get_right() const
  {
    return *right;
  }

  void print(std::ostream &out) const override
  {
    out << "(" << *left << " > " << *right << ")";
  }
};

class less_thant : public bool_exprt
{
private:
  std::unique_ptr<real_exprt> left;
  std::unique_ptr<real_exprt> right;

public:
  less_thant(
    std::unique_ptr<real_exprt> left,
    std::unique_ptr<real_exprt> right)
    : left(std::move(left)), right(std::move(right))
  {
  }
  
  std::unique_ptr<bool_exprt> clone() const override
  {
    return std::make_unique<less_thant>(left->clone(), right->clone());
  }

  std::string get_type() const override
  {
    return "less_thant";
  }

  real_exprt &get_left() const
  {
    return *left;
  }

  real_exprt &get_right() const
  {
    return *right;
  }

  void print(std::ostream &out) const override
  {
    out << "(" << *left << " < " << *right << ")";
  }
};

class greater_equalt : public bool_exprt
{
private:
  std::unique_ptr<real_exprt> left;
  std::unique_ptr<real_exprt> right;

public:
  greater_equalt(
    std::unique_ptr<real_exprt> left,
    std::unique_ptr<real_exprt> right)
    : left(std::move(left)), right(std::move(right))
  {
  }
  
  std::unique_ptr<bool_exprt> clone() const override
  {
    return std::make_unique<greater_equalt>(left->clone(), right->clone());
  }

  std::string get_type() const override
  {
    return "greater_equalt";
  }

  real_exprt &get_left() const
  {
    return *left;
  }

  real_exprt &get_right() const
  {
    return *right;
  }

  void print(std::ostream &out) const override
  {
    out << "(" << *left << " >= " << *right << ")";
  }
};

class less_equalt : public bool_exprt
{
private:
  std::unique_ptr<real_exprt> left;
  std::unique_ptr<real_exprt> right;

public:
  less_equalt(
    std::unique_ptr<real_exprt> left,
    std::unique_ptr<real_exprt> right)
    : left(std::move(left)), right(std::move(right))
  {
  }
  
  std::unique_ptr<bool_exprt> clone() const override
  {
    return std::make_unique<less_equalt>(left->clone(), right->clone());
  }

  std::string get_type() const override
  {
    return "less_equalt";
  }

  real_exprt &get_left() const
  {
    return *left;
  }

  real_exprt &get_right() const
  {
    return *right;
  }

  void print(std::ostream &out) const override
  {
    out << "(" << *left << " <= " << *right << ")";
  }
};

class equalt : public bool_exprt
{
private:
  std::unique_ptr<real_exprt> left;
  std::unique_ptr<real_exprt> right;

public:
  equalt(std::unique_ptr<real_exprt> left, std::unique_ptr<real_exprt> right)
    : left(std::move(left)), right(std::move(right))
  {
  }
  
  std::unique_ptr<bool_exprt> clone() const override
  {
    return std::make_unique<equalt>(left->clone(), right->clone());
  }

  std::string get_type() const override
  {
    return "equalt";
  }

  real_exprt &get_left() const
  {
    return *left;
  }

  real_exprt &get_right() const
  {
    return *right;
  }

  void print(std::ostream &out) const override
  {
    out << "(" << *left << " = " << *right << ")";
  }
};

class not_equalt : public bool_exprt
{
private:
  std::unique_ptr<real_exprt> left;
  std::unique_ptr<real_exprt> right;

public:
  not_equalt(
    std::unique_ptr<real_exprt> left,
    std::unique_ptr<real_exprt> right)
    : left(std::move(left)), right(std::move(right))
  {
  }
  
  std::unique_ptr<bool_exprt> clone() const override
  {
    return std::make_unique<not_equalt>(left->clone(), right->clone());
  }

  std::string get_type() const override
  {
    return "not_equalt";
  }

  real_exprt &get_left() const
  {
    return *left;
  }

  real_exprt &get_right() const
  {
    return *right;
  }

  void print(std::ostream &out) const override
  {
    out << "(" << *left << " != " << *right << ")";
  }
};

/// Operations over booleans
class nott : public bool_exprt
{
private:
  std::unique_ptr<bool_exprt> value;

public:
  nott(std::unique_ptr<bool_exprt> value) : value(std::move(value))
  {
  }
  
  std::unique_ptr<bool_exprt> clone() const override
  {
    return std::make_unique<nott>(value->clone());
  }

  bool_exprt &get_value() const
  {
    return *value;
  }

  std::string get_type() const override
  {
    return "nott";
  }

  void print(std::ostream &out) const override
  {
    out << "(not " << *value << ")";
  }
};

class implyt : public bool_exprt
{
private:
  std::unique_ptr<bool_exprt> left;
  std::unique_ptr<bool_exprt> right;

public:
  implyt(std::unique_ptr<bool_exprt> left, std::unique_ptr<bool_exprt> right)
    : left(std::move(left)), right(std::move(right))
  {
  }
  
  std::unique_ptr<bool_exprt> clone() const override
  {
    return std::make_unique<implyt>(left->clone(), right->clone());
  }

  std::string get_type() const override
  {
    return "implyt";
  }

  bool_exprt &get_left() const
  {
    return *left;
  }

  bool_exprt &get_right() const
  {
    return *right;
  }

  void print(std::ostream &out) const override
  {
    out << "(" << *left << " => " << *right << ")";
  }
};

class andt : public bool_exprt
{
private:
  std::vector<std::unique_ptr<bool_exprt>> operands;

public:
  andt(std::vector<std::unique_ptr<bool_exprt>> operands)
    : operands(std::move(operands))
  {
  }
  
  std::unique_ptr<bool_exprt> clone() const override
  {
    std::vector<std::unique_ptr<bool_exprt>> new_ops;
    for (auto &it : operands)
      new_ops.push_back(it->clone());
    return std::make_unique<andt>(std::move(new_ops));
  }

  std::string get_type() const override
  {
    return "andt";
  }

  const std::vector<std::unique_ptr<bool_exprt>> &get_operands() const
  {
    return operands;
  }

  void print(std::ostream &out) const override
  {
    out << "(and ";
    for (size_t i = 0; i < operands.size() - 1; i++)
      out << *operands[i] << " ";
    out << *operands.back() << ")";
  }
};

class ort : public bool_exprt
{
private:
  std::vector<std::unique_ptr<bool_exprt>> operands;

public:
  ort(std::vector<std::unique_ptr<bool_exprt>> operands)
    : operands(std::move(operands))
  {
  }
  
  std::unique_ptr<bool_exprt> clone() const override
  {
    std::vector<std::unique_ptr<bool_exprt>> new_ops;
    for (auto &it : operands)
      new_ops.push_back(it->clone());
    return std::make_unique<ort>(std::move(new_ops));
  }

  std::string get_type() const override
  {
    return "ort";
  }

  const std::vector<std::unique_ptr<bool_exprt>> &get_operands() const
  {
    return operands;
  }

  void print(std::ostream &out) const override
  {
    out << "(or ";
    for (size_t i = 0; i < operands.size() - 1; i++)
      out << *operands[i] << " ";
    out << *operands.back() << ")";
  }
};

class xort : public bool_exprt
{
private:
  std::vector<std::unique_ptr<bool_exprt>> operands;

public:
  xort(std::vector<std::unique_ptr<bool_exprt>> operands)
    : operands(std::move(operands))
  {
  }

  std::unique_ptr<bool_exprt> clone() const override
  {
    std::vector<std::unique_ptr<bool_exprt>> new_ops;
    for (auto &it : operands)
      new_ops.push_back(it->clone());
    return std::make_unique<xort>(std::move(new_ops));
  }

  std::string get_type() const override
  {
    return "xort";
  }

  const std::vector<std::unique_ptr<bool_exprt>> &get_operands() const
  {
    return operands;
  }

  void print(std::ostream &out) const override
  {
    out << "(xor ";
    for (size_t i = 0; i < operands.size() - 1; i++)
      out << *operands[i] << " ";
    out << *operands.back() << ")";
  }
};

#endif // PROBREACH_EXPR_H
