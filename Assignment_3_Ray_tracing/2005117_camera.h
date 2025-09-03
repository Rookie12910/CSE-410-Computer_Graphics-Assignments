#include "2005117_vector3D.h"

class Camera
{
public:
    float speed = 2;
    float rot_speed = 0.5;
    Vector3D eye, look_at, up, view_direction,right_direction;
    Camera(const Vector3D &eye, const Vector3D &look_at, const Vector3D &up)
    {
        this->eye = eye;
        this->look_at = look_at;
        this->up = up;
        this->view_direction = look_at - eye;
        this->view_direction.normalize();
        if(fabs(view_direction.dot(up)) < 1e-6f)
        {
            this->up.normalize();
            this->right_direction = view_direction.cross(up);
        }
        else
        {
            this->right_direction.x = view_direction.y;
            this->right_direction.y = -view_direction.x;
            this->right_direction.z = 0;
            this->right_direction.normalize();
            this->up = right_direction.cross(view_direction);
        }
    }
    void move_forward() { 
        eye = eye + speed * view_direction;
        look_at = eye + view_direction;
    }
    void move_backward() { 
        eye = eye - speed * view_direction;
        look_at = eye + view_direction;}
    void move_left() { 
        eye = eye - speed * right_direction;
        look_at = eye + view_direction;}
    void move_right() { 
        eye = eye + speed * right_direction;
        look_at = eye + view_direction;
    }
    void move_up() { 
        eye = eye + speed * up;
        look_at = eye + view_direction;}
    void move_down() {
         eye = eye - speed * up;
         look_at = eye + view_direction;
        }
    void look_left() { 
        view_direction = view_direction.rotate(up, rot_speed);
        right_direction = right_direction.rotate(up, rot_speed); 
        look_at = eye + view_direction;
    }
    void look_right() { 
        view_direction = view_direction.rotate(up, -rot_speed);
        right_direction = right_direction.rotate(up, -rot_speed);
        look_at = eye + view_direction; 
    }
    void look_up() { 
        view_direction = view_direction.rotate(right_direction, rot_speed);
        up = up.rotate(right_direction, rot_speed); 
        look_at = eye + view_direction;
    }
    void look_down() { 
        view_direction = view_direction.rotate(right_direction, -rot_speed);
        up = up.rotate(right_direction, -rot_speed); 
        look_at = eye + view_direction;
    }
    void tilt_clockwise() { 
        right_direction = right_direction.rotate(view_direction, rot_speed);
        up = up.rotate(view_direction, rot_speed);
        look_at = eye + view_direction; 

    }
    void tilt_counterclockwise() { 
        right_direction = right_direction.rotate(view_direction, -rot_speed);
        up = up.rotate(view_direction, -rot_speed); 
        look_at = eye + view_direction;
    }

    /*void move_up_same_ref() {
        double prev_dist = eye.length();
        eye.y += speed;
        double cur_dist = eye.length();
        double cosAngle = (prev_dist*prev_dist + cur_dist*cur_dist - speed*speed)
                        / (2 * prev_dist * cur_dist);
        cosAngle = std::max(-1.0, std::min(1.0, cosAngle));
        double angle = std::acos(cosAngle) * 180.0 / M_PI;
        view_direction = view_direction.rotate(right_direction, -angle);
        up   = up.rotate(right_direction,   -angle);
        right_direction = view_direction.cross(up);
        right_direction.normalize();
        look_at = eye + view_direction;
    }

    void move_down_same_ref() {
        double prev_dist = eye.length();
        eye.y -= speed;
        double cur_dist = eye.length();

        double cosAngle = (prev_dist*prev_dist + cur_dist*cur_dist - speed*speed)
                        / (2 * prev_dist * cur_dist);
        cosAngle = std::max(-1.0, std::min(1.0, cosAngle));
        double angle = std::acos(cosAngle) * 180.0 / M_PI;
        view_direction = view_direction.rotate(right_direction, angle);
        up   = up.rotate(right_direction, angle);
        right_direction = view_direction.cross(up);
        right_direction.normalize();
        look_at = eye + view_direction;
    }*/

};