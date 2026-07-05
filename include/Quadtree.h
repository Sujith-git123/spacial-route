#include<vector>
#include "Points.h"
class QuadNode{
private:
    static const int CAPACITY = 4; // this was the capcity if the no of points in that code exceeds the this capacity the node need to be split;

    BoundingBox boundary; // this was the boundary of this node
    std::vector<Points> points; // the points that was reside in this node;

    QuadNode *ne,*nw,*se,*sw; // the pointers to its children node;

    bool is_splitted; // a boolean flag indicating if this was already split or not?

public:
    // initialiing the node with its spacial boundry and the other's residing in the node;
    QuadNode(BoundingBox box):boundary(box),ne(nullptr),nw(nullptr),se(nullptr),sw(nullptr),is_splitted(false){}

    // destructor
    ~QuadNode(){
      delete ne;
      delete nw;
      delete se;
      delete sw;
    }
    // inserting the points in this node
    bool insert(const Points &p){
      if(!boundary.contains(p)){
        return false;
      }
      if(points.size() < CAPACITY && !is_splitted){
        points.push_back(p);
        return true;
      }
      if(!is_splitted){
        subdivide();
      }
      if(nw -> insert(p))return true;
      if(ne -> insert(p))return true;
      if(sw -> insert(p))return true;
      if(se -> insert(p))return true;
      return false;
    }
    // we subdevied the node if the no of points in the node exceeds the maximum capacity
    void subdivide(){
        double x_mid = boundary.x_min + (boundary.x_max - boundary.x_min) / 2.0;
        double y_mid = boundary.y_min + (boundary.y_max - boundary.y_min) / 2.0;

        // subdivide the node
        nw = new QuadNode(BoundingBox{boundary.x_min, y_mid, x_mid, boundary.x_max});
        ne = new QuadNode(BoundingBox{x_mid, y_mid, boundary.x_max, boundary.x_max});
        sw = new QuadNode(BoundingBox{boundary.x_min, boundary.y_min, x_mid, y_mid});
        se = new QuadNode(BoundingBox{x_mid, boundary.y_min, boundary.x_max, y_mid});


        is_splitted = true;
        // marked this one as subdiveded 
        // move the ponits to optimze the space complexity
        for(const auto &p:points){
          if(nw -> boundary.contains(p))nw -> insert(p);
          else if(ne -> boundary.contains(p))ne -> insert(p);
          else if(sw -> boundary.contains(p))sw -> insert(p);
          else se -> insert(p);
        }

        // clearing the points in the parent section 
        points.clear();
    }

    // this was to query the node effeciantly

    void query_range(const BoundingBox &range,std::vector<Points> &found_points){
      // the range was lies outside this node's range
      if(!boundary.intersects(range)){
        return ;
      }

      // first store all the points in this range

      for(const auto& p:points){
        // this will store the points in the node which was inside the search range
          if(range.contains(p)){
            found_points.push_back(p);
          }
      }

      if(is_splitted){
        // search all it's children node
          nw -> query_range(range,found_points);
          ne -> query_range(range,found_points);
          sw -> query_range(range,found_points);
          se -> query_range(range,found_points);
      }
    }

    // remove fundtion to dynimycally modyfiing the points in the quad tree

    bool remove(const Points& point){
      if(!boundary.contains(point)){
        return false;
      }
      for(auto it = points.begin();it!=points.end();it++){
        if(it -> id == point.id){
          points.erase(it);
          return true;
        }
      }
      if(is_splitted){
        if(nw -> remove(point))return true;
        if(ne -> remove(point))return true;
        if(sw -> remove(point))return true;
        if(se -> remove(point))return true;
      }
      return false;
    }

    // this was the function to update the old coordinates position to new coordinates position

    bool update(const Points&old_pos,const Points&new_pos){
      // we can't directly update the old_pos to new_pos beacause we don't know is the old_pos was valid or not which means we don't know if the old pos was already in the given space so instead we just remove the old pos if it was there na it will return true if returns true means the pos was threre in the given spacial range ok so we can just insert the new postion of the thing
      if(remove(old_pos)){
        // if the insertion was success na it will return true or it will return false
        return insert(new_pos);
      }
      // this was return false because the old_pos given was not valid
      return false;
    }
};