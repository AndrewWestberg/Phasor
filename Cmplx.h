//Cmplx.h header file
#include <math.h>
#include <iostream>

class Cmplx
{
private:
	double re;
	double im;
public:
	Cmplx(double x=0, double y=0)
	{
		re=x; 
		im=y;
	}

	double getre()
	{
		return re;
	}
	double getim()
	{
		return im;
	}
	void Setcomplex(double r, double i)
	{
		re=r;
		im=i;
	}
	void setre(double r)
	{
		re=r;
	}
	void setim(double i)
	{
		im=i;
	}
	char* getstring(char *str, size_t dstSize)
	{
		if(im<0.0)
			sprintf_s(str, dstSize, "%1.2f - j%1.2f",re,-im);
		else
			sprintf_s(str, dstSize, "%1.2f + j%1.2f",re,im);
		return(str);
	}
	char* getdetailedstring(char *str, size_t dstSize)
	{
		if(im<0.0)
			sprintf_s(str, dstSize, "%1.6f - j%1.6f",re,-im);
		else
			sprintf_s(str, dstSize, "%1.6f + j%1.6f",re,im);
		return(str);
	}
	friend Cmplx operator+(const Cmplx &l, const Cmplx &r)
	{
		return Cmplx(l.re + r.re, l.im + r.im); 
	}
	friend Cmplx operator-(const Cmplx &l, const Cmplx &r)
	{
		return Cmplx(l.re - r.re, l.im - r.im);
	}
	friend Cmplx operator*(const Cmplx &l, const Cmplx &r)
	{
		return Cmplx(l.re*r.re-l.im*r.im, l.re*r.im+l.im*r.re);
	}
	friend Cmplx operator/(const Cmplx &l, const Cmplx &r)
	{
		return Cmplx((l.re*r.re+l.im*r.im)/(pow(r.re,2)+pow(r.im,2)), (l.im*r.re-l.re*r.im)/(pow(r.re,2)+pow(r.im,2)));
	}
	friend Cmplx operator-(const Cmplx &r)
	{
		return Cmplx(-r.re, -r.im);
	}
	friend Cmplx sqr(const Cmplx &c)
	{
		return c*c;
	}
	friend Cmplx sqrt(const Cmplx &c)
	{
		double mag, theta;
		mag = sqrt(sqrt(pow(c.re,2)+pow(c.im,2)));
		theta = atan(c.im/c.re)/2;
		return Cmplx(mag*cos(theta),mag*sin(theta));
	}
	friend double abs(const Cmplx &c)
	{
		return (sqrt(pow(c.re,2)+pow(c.im,2)));
	}
};//end class Cmplx
