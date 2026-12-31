////////////////////////////////////////////////////////////////////////////
//	Module 		: associative_vector_compare_predicate.h
//	Created 	: 14.10.2005
//  Modified 	: 14.10.2005
//	Author		: Dmitriy Iassenev
//	Description : associative vector compare predicate template class
////////////////////////////////////////////////////////////////////////////

#pragma once

template <typename T>
struct av_key_alias
{
    typedef T _key_type;
};
template <typename T>
struct av_data_alias
{
    typedef T _data_type;
};
template <typename T>
struct av_pred_alias
{
    typedef T _compare_predicate_type;
};

template <
    typename _key_type,
    typename _data_type,
    typename _compare_predicate_type>
class associative_vector_compare_predicate : public _compare_predicate_type,
                                             public av_key_alias<_key_type>,
                                             public av_data_alias<_data_type>,
                                             public av_pred_alias<_compare_predicate_type>
{
private:
    typedef _compare_predicate_type inherited;

public:
    typedef std::pair<_key_type, _data_type> value_type;

public:
    IC associative_vector_compare_predicate();
    IC associative_vector_compare_predicate(const _compare_predicate_type& compare_predicate);
    IC bool operator()(const _key_type& lhs, const _key_type& rhs) const;
    IC bool operator()(const value_type& lhs, const value_type& rhs) const;
    IC bool operator()(const value_type& lhs, const _key_type& rhs) const;
    IC bool operator()(const _key_type& lhs, const value_type& rhs) const;
};

#include "associative_vector_compare_predicate_inline.h"
