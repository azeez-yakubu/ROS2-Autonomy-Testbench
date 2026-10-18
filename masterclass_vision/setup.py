from setuptools import find_packages, setup

package_name = 'masterclass_vision'

setup(
    name=package_name,
    version='0.0.1',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='yakubu-abdulazeez',
    maintainer_email='azeezoladimeji.yakubu@gmail.com',
    description='YOLO AI Real-Time Object Tracking perception Node for Masterclass Workstation',
    license='Apache-2.0',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'linkedin_demo = masterclass_vision.linkedin_demo:main',
        ],
    },
)
