#pragma once
#include <cstdint>
#include <cstring>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
// ---- minimal Unity 2020.3 file model: UnityFS bundles, serialized files, type-tree driven objects ----
typedef std::string Bytes;
struct TNode{ std::string type,name; int size=0; uint32_t meta=0; std::vector<TNode> kids; };
struct V{ const TNode* n=nullptr; Bytes raw; std::vector<V> kids; // raw: scalar / string / byte array; kids: fields or array items
 V& operator[](const char* k){ for(auto& x:kids) if(x.n->name==k) return x; throw std::runtime_error(std::string("no field ")+k); }
 bool has(const char* k){ for(auto& x:kids) if(x.n->name==k) return true; return false; }
 int64_t i() const { int64_t r=0; memcpy(&r,raw.data(),raw.size()); if(raw.size()==4) r=(int32_t)r; return r; }
 void set(int64_t v){ memcpy(&raw[0],&v,raw.size()); }
 V item(int64_t v) const { V x; x.n=&n->kids[0].kids[1]; x.raw.assign(x.n->size,0); x.set(v); return x; } }; // new scalar item for this array
V readV(const TNode& n,const Bytes& b,size_t& p); void writeV(const V& v,Bytes& o);
struct Obj{ int64_t id; size_t start; uint32_t size; int type; size_t entry; int cls; std::unique_ptr<Bytes> neu; };
struct SFile{ Bytes b; size_t data=0; int platform=0; size_t platformAt=0; std::vector<int> cls; std::vector<std::shared_ptr<TNode>> tree; std::vector<Obj> objs; void parse(); Bytes build(); };
struct FNode{ std::string name; uint32_t flags; Bytes data; };
struct Bundle{ Bytes head; uint32_t flags=0; std::vector<FNode> files; void load(const std::string& path); void save(const std::string& path,int threads=1); };
Bytes lz4d(const char* s,size_t n,size_t out); Bytes lz4c(const Bytes& s);
Bytes readFile(const std::string& p); void writeFile(const std::string& p,const Bytes& b);
