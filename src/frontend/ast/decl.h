//
// Created by fedor on 01/09/2026.
//

#ifndef PROBREACH_DECL_H
#define PROBREACH_DECL_H

#include <string>
#include <ostream>
#include <memory>
#include <sstream>

#include "symbol.h"
#include "expr.h"
#include "dist.h"
#include "interval.h"

class declt
{
protected:
  std::unique_ptr<symbolt> sym;

public:
  declt(std::unique_ptr<symbolt> sym) : sym(std::move(sym))
  {
  }

  virtual std::string get_type() const = 0;
  virtual ~declt() = default;
  virtual void print(std::ostream &out) const = 0;

  const symbolt &get_symbol() const
  {
    return *sym;
  }

  friend std::ostream &operator<<(std::ostream &os, const declt &e)
  {
    e.print(os);
    return os;
  }
};

class const_declt : public declt
{
private:
  std::unique_ptr<numbert> value;

public:
  const_declt(std::unique_ptr<symbolt> sym, std::unique_ptr<numbert> value)
    : declt(std::move(sym)), value(std::move(value))
  {
  }

  std::string get_type() const override
  {
    return "const_declt";
  }

  void print(std::ostream &out) const override
  {
    out << "[" << *value << "] " << *sym;
  }

  numbert &get_value()
  {
    return *value;
  }
};

class var_declt : public declt
{
private:
  std::unique_ptr<intervalt> domain;

public:
  var_declt(std::unique_ptr<symbolt> sym, std::unique_ptr<intervalt> domain)
    : declt(std::move(sym)), domain(std::move(domain))
  {
  }

  std::string get_type() const override
  {
    return "var_declt";
  }

  void print(std::ostream &out) const override
  {
    out << *domain << " " << *sym;
  }

  intervalt &get_domain()
  {
    return *domain;
  }
};

class time_declt : public var_declt
{
private:
  std::unique_ptr<symbolt> mode_id;

  static std::unique_ptr<symbolt> make_name(
    const symbolt &sym, 
    const symbolt &mode_id)
  {
    std::stringstream s;
    s << sym.get_value() << "@" << mode_id.get_value();
    return std::make_unique<symbolt>(s.str());
  }

public:
  time_declt(
      std::unique_ptr<symbolt> sym, 
      std::unique_ptr<intervalt> domain,
      std::unique_ptr<symbolt> mode_id) : 
    var_declt(
        make_name(*sym, *mode_id), 
        std::move(domain)), 
    mode_id(std::move(mode_id))
  {
  }

  std::string get_type() const override
  {
    return "time_declt";
  }

  symbolt &get_mode_id()
  {
    return *mode_id;
  }
};


class dist_declt : public declt
{
private:
  std::unique_ptr<distt> dist;

public:
  dist_declt(std::unique_ptr<symbolt> sym, std::unique_ptr<distt> dist)
    : declt(std::move(sym)), dist(std::move(dist))
  {
  }

  std::string get_type() const override
  {
    return "dist_declt";
  }

  void print(std::ostream &out) const override
  {
    out << *dist << " " << *sym;
  }

  distt &get_dist()
  {
    return *dist;
  }
};
#endif // PROBREACH_DECL_H
