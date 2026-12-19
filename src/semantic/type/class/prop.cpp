#include <libulam/assert.hpp>
#include <libulam/semantic/type/class.hpp>
#include <libulam/semantic/type/class/prop.hpp>

namespace ulam {

RValue Prop::load(DataPtr obj) const {
    if (obj->is_ph())
        return type()->construct_ph();
    auto off = data_off_in(obj);
    return type()->canon()->load(obj->bits(), off);
}

void Prop::store(DataPtr obj, RValue&& rval) const {
    ulam_assert(!obj->is_ph());
    auto off = data_off_in(obj);
    type()->canon()->store(obj->bits(), off, std::move(rval));
}

bitsize_t Prop::data_off_in(Ref<const Class> derived) const {
    auto off = data_off();
    if (derived != cls())
        off += derived->base_off(cls());
    return off;
}

bitsize_t Prop::data_off_in(DataPtr obj) const {
    ulam_assert(obj->type()->is_class());
    auto obj_cls = obj->type()->as_class();
    ulam_assert(cls()->is_same_or_base_of(obj_cls));
    return data_off_in(obj_cls);
}

bitsize_t Prop::data_off() const {
    ulam_assert(has_data_off());
    return _data_off;
}

void Prop::set_data_off(bitsize_t off) {
    ulam_assert(!has_data_off());
    _data_off = off;
}

bool Prop::has_default_value() const { return !_default_value.empty(); }

const RValue& Prop::default_value() const {
    ulam_assert(has_default_value());
    return _default_value;
}

void Prop::set_default_value(RValue&& rval) {
    ulam_assert(!has_default_value());
    _default_value = std::move(rval);
}

} // namespace ulam
