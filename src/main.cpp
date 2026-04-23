#include <iostream>

struct quat
{
    double w;
    double x;
    double y;
    double z; 

    std::string to_string()
    {
        std::string res = "q(";
        res += (std::to_string(w) + "," + std::to_string(x) + "," + std::to_string(y) + "," + std::to_string(z) + ")");
        return res;
    }

};

struct vec
{
    double w;
    double x;
    double y;
    double z;

    vec(double a, double b, double c):
    w(0), x(a), y(b), z(c) {}

    vec(double r, double a, double b, double c):
    w(r), x(a), y(b), z(c) {}

    quat as_quat() const
    {
        return quat(w, x, y, z);
    }

    std::string to_string()
    {
        std::string res = "p(";
        if (w != 0) { res += (std::to_string(w) + ","); }
        res += (std::to_string(x) + "," + std::to_string(y) + "," + std::to_string(z) + ")");
        return res;
    }
};


quat conjugate(const quat& q)
{
    return quat(q.w, -q.x, -q.y, -q.z);
};


quat multiply(const quat& q, const quat& p)
{
    return quat(
        q.w * p.w - q.x * p.x - q.y * p.y - q.z * p.z,
        q.x * p.w + q.w * p.x + q.y * p.z - q.z * p.y,
        q.y * p.w + q.w * p.y - q.x * p.z + q.z * p.x,
        q.z * p.w + q.w * p.z + q.x * p.y - q.y * p.x
    );
}

quat rotate(const vec& point, const quat& quaternion)
{
    const quat quaternion_1 = conjugate(quaternion);
    const quat temp = multiply(quaternion, point.as_quat());
    return multiply(temp, quaternion_1);
}

int main()
{
    vec point(1.0, 1.0, 1.0);
    quat quaternion1(0.808, 0.492, -0.015, 0.325);
    quat quaternion2(0.271, 0.271, 0.653, 0.653);

    quat res1 = rotate(point, quaternion1);
    quat res2 = rotate(point, quaternion2);

    std::cout << point.to_string() << " rotated by " << quaternion1.to_string() << " = " << res1.to_string() << "\n";
    std::cout << point.to_string() << " rotated by " << quaternion2.to_string() << " = " << res2.to_string() << "\n";

    // p(1.000000,1.000000,1.000000) rotated by q(0.808000,0.492000,-0.015000,0.325000) = q(-0.000000,0.544678,0.011018,1.645562)
    // p(1.000000,1.000000,1.000000) rotated by q(0.271000,0.271000,0.653000,0.653000) = q(0.000000,0.001916,1.413788,0.999700)
    return 0;
}