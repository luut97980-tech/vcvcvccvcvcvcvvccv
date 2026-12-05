#include "license_policy.hpp"
#include <cassert>
#include <limits>
int main(){
    vt::license::Session s;
    assert(!s.valid(100)); // cold start has no authorization
    auto id=s.begin();
    assert(!s.grant(id,403,true,false,100,300));
    assert(!s.grant(id,200,false,false,100,300));
    assert(!s.grant(id,200,true,true,100,300)); // release_not_approved is not success
    assert(!s.grant(id,200,true,false,100,0));
    assert(!s.grant(id,200,true,false,100,-1));
    assert(!s.grant(id,200,true,false,100,std::numeric_limits<double>::quiet_NaN()));
    assert(!s.grant(id,200,true,false,100,std::numeric_limits<double>::infinity()));
    assert(s.grant(id,200,true,false,100,999999));
    assert(!s.valid(99)&&s.valid(100)&&s.valid(399.9)&&!s.valid(400));
    auto renewal=s.begin();
    assert(!s.grant(id,200,true,false,200,300)); // stale completion
    assert(s.valid(200)); // beginning renewal does not extend deadline
    assert(!s.grant(renewal,503,true,false,200,300));
    assert(!s.valid(400));
    assert(s.grant(renewal,200,true,false,400,10));
    assert(s.valid(409)&&!s.valid(410));
    s.revoke();
    assert(!s.valid(405)&&!s.grant(renewal,200,true,false,405,300));
}
