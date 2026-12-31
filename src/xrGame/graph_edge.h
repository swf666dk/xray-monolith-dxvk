////////////////////////////////////////////////////////////////////////////
//	Module 		: CEdge.h
//	Created 	: 14.01.2004
//  Modified 	: 19.02.2005
//	Author		: Dmitriy Iassenev
//	Description : Graph edge class template
////////////////////////////////////////////////////////////////////////////

#pragma once
#ifndef XR_GRAPH_TYPE_ALIASES
#define XR_GRAPH_TYPE_ALIASES
template <typename T>
struct xr_vertex_id_alias
{
    typedef T _vertex_id_type;
};
template <typename T>
struct xr_edge_weight_type_alias
{
    typedef T _edge_weight_type;
};
template <typename T>
struct xr_vertex_type_alias
{
    typedef T _vertex_type;
};
#endif

template <typename _edge_weight_type, typename _vertex_type>
class CEdgeBase : public xr_edge_weight_type_alias<_edge_weight_type>, public xr_vertex_type_alias<_vertex_type>
{
public:
    typedef typename _vertex_type::_vertex_id_type _vertex_id_type;

private:
    _edge_weight_type m_weight;
    _vertex_type* m_vertex;

public:
    IC CEdgeBase(const _edge_weight_type& weight, _vertex_type* vertex);
    IC const _edge_weight_type& weight() const;
    IC _vertex_type* vertex() const;
    IC const _vertex_id_type& vertex_id() const;
};

template <typename _edge_weight_type, typename _vertex_type, typename _edge_data_type>
class CEdge : public CEdgeBase<_edge_weight_type, _vertex_type>
{
private:
    typedef CEdgeBase<_edge_weight_type, _vertex_type> inherited;

protected:
    typedef typename inherited::_vertex_id_type _vertex_id_type;

private:
    _edge_data_type m_data;

public:
    IC CEdge(const _edge_weight_type& weight, _vertex_type* vertex);
    IC bool operator==(const _vertex_id_type& vertex_id) const;
    IC bool operator==(const CEdge& obj) const;
    IC const _edge_data_type& data() const;
    IC _edge_data_type& data();
};

template <typename _edge_weight_type, typename _vertex_type>
class CEdge<_edge_weight_type, _vertex_type, xr_empty> : public CEdgeBase<_edge_weight_type, _vertex_type>
{
private:
    typedef CEdgeBase<_edge_weight_type, _vertex_type> inherited;
    using _vertex_id_type = typename inherited::_vertex_id_type;

public:
    IC CEdge(const _edge_weight_type& weight, _vertex_type* vertex);
    IC bool operator==(const _vertex_id_type& vertex_id) const;
    IC bool operator==(const CEdge& obj) const;
};

#include "graph_edge_inline.h"
