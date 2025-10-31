#ifndef BVH_H
#define BVH_H

#include "vec3.h"
#include "ray.h"
#include "triangle.h"
#include <vector>
#include <algorithm>
#include <memory>

struct AABB {
    vec3 min;
    vec3 max;

    AABB() : min(1e30f, 1e30f, 1e30f), max(-1e30f, -1e30f, -1e30f) {}

    AABB(const vec3& minPoint, const vec3& maxPoint) : min(minPoint), max(maxPoint) {}

    void expand(const vec3& point) {
        min.x = std::min(min.x, point.x);
        min.y = std::min(min.y, point.y);
        min.z = std::min(min.z, point.z);
        max.x = std::max(max.x, point.x);
        max.y = std::max(max.y, point.y);
        max.z = std::max(max.z, point.z);
    }

    void expand(const AABB& box) {
        expand(box.min);
        expand(box.max);
    }

    vec3 center() const {
        return (min + max) * 0.5f;
    }

    float surfaceArea() const {
        vec3 d = max - min;
        return 2.0f * (d.x * d.y + d.x * d.z + d.y * d.z);
    }

    bool intersect(const Ray& ray, float tMin, float tMax) const {
        vec3 invDir(1.0f / ray.direction.x, 1.0f / ray.direction.y, 1.0f / ray.direction.z);
        
        float t1 = (min.x - ray.origin.x) * invDir.x;
        float t2 = (max.x - ray.origin.x) * invDir.x;
        float t3 = (min.y - ray.origin.y) * invDir.y;
        float t4 = (max.y - ray.origin.y) * invDir.y;
        float t5 = (min.z - ray.origin.z) * invDir.z;
        float t6 = (max.z - ray.origin.z) * invDir.z;
        
        float tMinX = std::min(t1, t2);
        float tMaxX = std::max(t1, t2);
        float tMinY = std::min(t3, t4);
        float tMaxY = std::max(t3, t4);
        float tMinZ = std::min(t5, t6);
        float tMaxZ = std::max(t5, t6);
        
        float tNear = std::max({tMinX, tMinY, tMinZ, tMin});
        float tFar = std::min({tMaxX, tMaxY, tMaxZ, tMax});
        
        return tNear <= tFar;
    }
};

struct BVHNode {
    AABB bounds;
    std::unique_ptr<BVHNode> left;
    std::unique_ptr<BVHNode> right;
    std::vector<int> triangleIndices;
    bool isLeaf;

    BVHNode() : isLeaf(false) {}
};

class BVH {
public:
    std::unique_ptr<BVHNode> root;
    std::vector<Triangle>* triangles;
    int maxLeafSize;
    int nodesCreated;

    BVH(std::vector<Triangle>* tris, int maxLeaf = 4) 
        : triangles(tris), maxLeafSize(maxLeaf), nodesCreated(0) {
        if (triangles && !triangles->empty()) {
            std::vector<int> indices(triangles->size());
            for (size_t i = 0; i < indices.size(); i++) {
                indices[i] = i;
            }
            root = build(indices, 0);
        }
    }

    bool intersect(const Ray& ray, float tMin, float tMax, HitRecord& rec) const {
        if (!root) return false;
        return intersectNode(root.get(), ray, tMin, tMax, rec);
    }

private:
    std::unique_ptr<BVHNode> build(std::vector<int>& indices, int depth) {
        nodesCreated++;
        auto node = std::make_unique<BVHNode>();
        
        AABB bounds;
        for (int idx : indices) {
            vec3 minBound, maxBound;
            (*triangles)[idx].getBounds(minBound, maxBound);
            bounds.expand(minBound);
            bounds.expand(maxBound);
        }
        node->bounds = bounds;
        
        if (indices.size() <= maxLeafSize) {
            node->isLeaf = true;
            node->triangleIndices = indices;
            return node;
        }
        
        int axis = depth % 3;
        std::sort(indices.begin(), indices.end(), [this, axis](int a, int b) {
            vec3 centroidA = (*triangles)[a].getCentroid();
            vec3 centroidB = (*triangles)[b].getCentroid();
            if (axis == 0) return centroidA.x < centroidB.x;
            else if (axis == 1) return centroidA.y < centroidB.y;
            else return centroidA.z < centroidB.z;
        });
        
        size_t mid = indices.size() / 2;
        std::vector<int> leftIndices(indices.begin(), indices.begin() + mid);
        std::vector<int> rightIndices(indices.begin() + mid, indices.end());
        
        node->isLeaf = false;
        node->left = build(leftIndices, depth + 1);
        node->right = build(rightIndices, depth + 1);
        
        return node;
    }

    bool intersectNode(const BVHNode* node, const Ray& ray, float tMin, float tMax, HitRecord& rec) const {
        if (!node->bounds.intersect(ray, tMin, tMax)) {
            return false;
        }
        
        if (node->isLeaf) {
            bool hitAnything = false;
            float closest = tMax;
            HitRecord tempRec;
            
            for (int idx : node->triangleIndices) {
                if ((*triangles)[idx].intersect(ray, tMin, closest, tempRec)) {
                    hitAnything = true;
                    closest = tempRec.t;
                    rec = tempRec;
                }
            }
            
            return hitAnything;
        }
        
        HitRecord leftRec, rightRec;
        bool hitLeft = intersectNode(node->left.get(), ray, tMin, tMax, leftRec);
        bool hitRight = intersectNode(node->right.get(), ray, tMin, tMax, rightRec);
        
        if (hitLeft && hitRight) {
            rec = (leftRec.t < rightRec.t) ? leftRec : rightRec;
            return true;
        } else if (hitLeft) {
            rec = leftRec;
            return true;
        } else if (hitRight) {
            rec = rightRec;
            return true;
        }
        
        return false;
    }
};

#endif
