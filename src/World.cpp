#include "World.h"

#include "Ray.h"
#include "RayCastTracer.h"
#include "DirectIlluminationTracer.h"
#include "RayCast.h"
#include "Whitted.h"
#include "Shape/Sphere.h"
#include "Shape/Cube.h"
#include "Shape/Cone.h"
#include "Shape/Cylindre.h"
#include "Shape/Disque.h"
#include "Shape/Plane.h"
#include "Shape/Triangle.h"
#include "Light/PointLight.h"
#include "Camera/Orthographic.h"
#include "Camera/Pinhole.h"
#include "Camera/ThinLens.h"
#include "Camera/FishEye.h"
#include "RandomSampler.h"
#include "StratifiedSampler.h"
#include "Material/Matte.h"
#include "Material/Phong.h"
#include "Material/Mirror.h"
#include "Texture/ConstantTexture.h"
#include "Texture/MatteT.h"
#include "Texture/ImageTexture.h"

World::World()
	: m_backgroundColor(0, 0, 0)
{

}

void World::build() {
	m_vp.setXRes(640);
	m_vp.setYRes(400);
	m_vp.setPixelSize(1.0);
	m_vp.setGamma(1.0);
	m_vp.setNbSamples(1);
	auto sampler = new StratifiedSampler(1);
	sampler->generateSamples();
	m_vp.setSampler(sampler);

	m_backgroundColor = RGBColor();
	m_pTracer = new Whitted(this, 5);
	auto cam = std::make_shared<Pinhole>();

	cam->setCenter(Point(0, 0, 150));
	cam->setLookAt(Point(0, 0, -1));
	cam->setUpVector(Vector(0, 1, 0));

	cam->buildCCS();
	m_pCamera = cam;

	//========================= TEXTURE ==================================
	auto blueTex = std::make_shared<ConstantTexture>();
	blueTex->setColor(RGBColor(0, 0, 1));
	auto greenTex = std::make_shared<ConstantTexture>();
	greenTex->setColor(RGBColor(0, 1, 0));
	auto cyanTex = std::make_shared<ConstantTexture>();
	cyanTex->setColor(RGBColor(0, 1, 1));
	auto redTex = std::make_shared<ConstantTexture>();
	redTex->setColor(RGBColor(1, 0, 0));
	auto mauveTex = std::make_shared<ConstantTexture>();
	mauveTex->setColor(RGBColor(1, 0, 1));
	auto jauneTex = std::make_shared<ConstantTexture>();
	jauneTex->setColor(RGBColor(1, 1, 0));
	auto whiteTex = std::make_shared<ConstantTexture>();
	whiteTex->setColor(RGBColor(1, 1, 1));

	Image worldImage = Image("2k_earth_daymap.jpg");
	auto imageTex = std::make_shared<ImageTexture>();
	imageTex->setImage(worldImage);

	// materiel pour texture
	auto blueMatTex = std::make_shared<MatteT>();
	blueMatTex->setCd(blueTex);
	blueMatTex->setKd(1.5);
	auto greenMatTex = std::make_shared<MatteT>();
	greenMatTex->setCd(greenTex);
	greenMatTex->setKd(1.5);
	auto cyanMatTex = std::make_shared<MatteT>();
	cyanMatTex->setCd(cyanTex);
	cyanMatTex->setKd(1.5);
	auto redMatTex = std::make_shared<MatteT>();
	redMatTex->setCd(redTex);
	redMatTex->setKd(1.5);
	auto mauveMatTex = std::make_shared<MatteT>();
	mauveMatTex->setCd(mauveTex);
	mauveMatTex->setKd(1.5);
	auto jauneMatTex = std::make_shared<MatteT>();
	jauneMatTex->setCd(jauneTex);
	jauneMatTex->setKd(1.5);
	auto imageMat = std::make_shared<MatteT>();
	imageMat->setCd(imageTex);
	imageMat->setKd(1.5);


	//======================== MATERIAUX =================================
	auto redMatte = std::make_shared<Matte>();
	redMatte->setCd(RGBColor(1, 0, 0));
	redMatte->setKd(1.5);

	auto greenMatte = std::make_shared<Matte>();
	greenMatte->setCd(RGBColor(0, 1, 0));
	greenMatte->setKd(1.5);

	auto blueMatte = std::make_shared<Matte>();
	blueMatte->setCd(RGBColor(0, 0, 1));
	blueMatte->setKd(1.5);

	auto cyanMatte = std::make_shared<Matte>();
	cyanMatte->setCd(RGBColor(0, 1, 1));
	cyanMatte->setKd(1.5);

	auto jauneMatte = std::make_shared<Matte>();
	jauneMatte->setCd(RGBColor(1, 1, 0));
	jauneMatte->setKd(1.5);

	auto mauveMatte = std::make_shared<Matte>();
	mauveMatte->setCd(RGBColor(1, 0, 1));
	mauveMatte->setKd(1.5);

	auto redGloss = std::make_shared<Phong>();
	redGloss->setCd(RGBColor(1, 0, 0));
	redGloss->setKd(1.5);
	redGloss->setKs(0.5);
	redGloss->setExponent(50);

	auto redMirror = std::make_shared<Mirror>();
	redMirror->setCd(RGBColor(1, 0, 0));
	redMirror->setKd(1);
	redMirror->setKs(0.5);
	redMirror->setKr(1);

	std::shared_ptr<Sphere> sphere = std::make_shared<Sphere>(50, RGBColor(1.0, 0, 0));
	sphere->setTransform(
		Transform::translate(-25, 0, -120)
	);
	sphere->setMaterial(mauveMatTex);
	m_objects.push_back(sphere);

	std::shared_ptr<Sphere> sphere2 = std::make_shared<Sphere>(100, RGBColor(1.0, 0, 0));
	sphere2->setTransform(
		Transform::translate(300, 0, -100)
	);
	sphere2->setMaterial(imageMat);
	m_objects.push_back(sphere2);

	std::shared_ptr<Cone> cone = std::make_shared<Cone>(100, 50, RGBColor(1.0, 0, 1.0));
	cone->setTransform(
		Transform::translate(5, 0, 0) *
		Transform::rotateZ(4)
	);
	cone->setMaterial(blueMatte);
	m_objects.push_back(cone);

	std::shared_ptr<Cube> cube = std::make_shared<Cube>(50, RGBColor(0, 1.0, 1.0));
	cube->setTransform(
		Transform::translate(0, 0, -50) *
		Transform::rotateZ(25) *
		Transform::rotateY(25) *
		Transform::rotateX(-5)
	);
	cube->setMaterial(redMirror);
	m_objects.push_back(cube);

	std::shared_ptr<Plane> plan = std::make_shared<Plane>(100, RGBColor(0, 0, 1.0));
	plan->setTransform(
		Transform::translate(100, 0, -75)
	);
	plan->setMaterial(cyanMatTex);
	m_objects.push_back(plan);

	std::shared_ptr<Disque> disk = std::make_shared<Disque>(40, 20, RGBColor(0, 0.5, 1.0));
	disk->setTransform(
		Transform::translate(100, 0, -50)
	);
	disk->setMaterial(jauneMatTex);
	m_objects.push_back(disk);

	std::shared_ptr<Triangle> tri = std::make_shared<Triangle>(Point(-0.5,-0.5,0), Point(0.5,-0.5,0), Point(0,0.5,0));
	tri->setColor(RGBColor(0, 1.0, 0));
	tri->setTransform(
		Transform::translate(100, 0, 10) * 
		Transform::scale(10,10,10)
	);
	tri->setMaterial(mauveMatte);
	m_objects.push_back(tri);

	std::shared_ptr<Cylindre> cyl = std::make_shared<Cylindre>(10, 50, RGBColor(1.0, 1.0, 0));
	cyl->setTransform(
		Transform::translate(-100, 0, 0) *
		Transform::rotateZ(25) *
		Transform::rotateY(25) *
		Transform::rotateX(-15) * 
		Transform::scale(3, 3, 3)
	);
	cyl->setMaterial(redGloss);
	m_objects.push_back(cyl);

	// Cr�e la grille avec tous les objets
	m_accel = std::make_unique<GridAccelerator>(m_objects);

	m_Lights.push_back(
		std::make_shared<PointLight>(
			0.7,
			RGBColor(1.0, 1.0, 1.0),
			Point(-50, 10, 120)
		)
	);

	m_Lights.push_back(
		std::make_shared<PointLight>(
			0.9,
			RGBColor(1.0, 1.0, 1.0),
			Point(200, -200, 500)
		)
	);
}