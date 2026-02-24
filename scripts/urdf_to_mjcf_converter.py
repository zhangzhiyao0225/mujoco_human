#!/usr/bin/env python3
"""
URDF to MJCF Converter
This script converts URDF files to MJCF format for use with MuJoCo simulator.
"""

import xml.etree.ElementTree as ET
import os
import argparse


def convert_urdf_to_mjcf(urdf_file_path, output_file_path=None):
    """
    Converts a URDF file to MJCF format
    
    Args:
        urdf_file_path: Path to the input URDF file
        output_file_path: Path to save the output MJCF file (optional)
    
    Returns:
        Path to the output MJCF file
    """
    # Parse the URDF file
    tree = ET.parse(urdf_file_path)
    root = tree.getroot()
    
    # Get the robot name from URDF
    robot_name = root.get('name', 'converted_robot')
    
    # Create the MJCF root element
    mjcf_root = ET.Element('mujoco')
    mjcf_root.set('model', robot_name)
    
    # Add compiler section
    compiler = ET.SubElement(mjcf_root, 'compiler')
    compiler.set('angle', 'degree')
    compiler.set('meshdir', 'meshes')  # Assuming meshes are in a 'meshes' subdirectory
    
    # Add option section
    option = ET.SubElement(mjcf_root, 'option')
    option.set('timestep', '0.005')
    option.set('gravity', '0 0 -9.81')
    
    # Add default settings
    default_root = ET.SubElement(mjcf_root, 'default')
    default_class = ET.SubElement(default_root, 'default')
    default_class.set('class', 'main')
    
    # Add worldbody
    worldbody = ET.SubElement(mjcf_root, 'worldbody')
    
    # Find base link
    base_link = root.find('link')
    if base_link is not None:
        base_link_name = base_link.get('name')
        
        # Create the root body
        root_body = ET.SubElement(worldbody, 'body')
        root_body.set('name', base_link_name)
        root_body.set('pos', '0 0 0.8')  # Start the robot slightly above ground
        
        # Process all links and joints
        process_links_and_joints(root, root_body, base_link_name)
    
    # Add floor
    floor_geom = ET.SubElement(worldbody, 'geom')
    floor_geom.set('name', 'floor')
    floor_geom.set('type', 'plane')
    floor_geom.set('size', '0 0 0.05')
    floor_geom.set('pos', '0 0 0')
    floor_geom.set('quat', '1 0 0 0')
    
    # Add light
    light = ET.SubElement(worldbody, 'light')
    light.set('name', 'sun')
    light.set('directional', 'true')
    light.set('diffuse', '.9 .9 .9')
    light.set('specular', '.3 .3 .3')
    light.set('pos', '0 0 10')
    light.set('dir', '0 0 -1')
    
    # Add actuator
    actuator = ET.SubElement(mjcf_root, 'actuator')
    # We'll add motors for revolute joints later
    
    # Add sensor
    sensor = ET.SubElement(mjcf_root, 'sensor')
    
    # Generate output file path if not provided
    if output_file_path is None:
        output_file_path = urdf_file_path.replace('.urdf', '_mjcf.xml')
    
    # Write the MJCF file
    indent_xml(mjcf_root)
    ET.ElementTree(mjcf_root).write(output_file_path, encoding='unicode', xml_declaration=True)
    
    print(f"Converted {urdf_file_path} to {output_file_path}")
    return output_file_path


def process_links_and_joints(urdf_root, parent_body, parent_link_name):
    """Process all links and joints in the URDF and convert them to MJCF format"""
    
    # Find all joints that connect to the parent link
    joints = urdf_root.findall('joint')
    for joint in joints:
        parent_link = joint.find('parent')
        if parent_link is not None and parent_link.get('link') == parent_link_name:
            child_link_name = joint.find('child').get('link')
            
            # Find the corresponding child link
            child_link = None
            for link in urdf_root.findall('link'):
                if link.get('name') == child_link_name:
                    child_link = link
                    break
            
            if child_link is not None:
                # Create a new body for this link
                child_body = ET.SubElement(parent_body, 'body')
                child_body.set('name', child_link_name)
                
                # Process origin (position and orientation)
                origin_elem = joint.find('origin')
                if origin_elem is not None:
                    xyz = origin_elem.get('xyz', '0 0 0')
                    rpy = origin_elem.get('rpy', '0 0 0')
                    
                    child_body.set('pos', xyz)
                    # Note: MuJoCo uses different rotation conventions, 
                    # this is simplified - you may need more sophisticated conversion
                    
                # Process joint
                joint_type = joint.get('type')
                axis_elem = joint.find('axis')
                limit_elem = joint.find('limit')
                
                if joint_type in ['revolute', 'continuous', 'prismatic']:
                    # Add joint element
                    mjcf_joint = ET.SubElement(child_body, 'joint')
                    mjcf_joint.set('name', joint.get('name'))
                    
                    if joint_type in ['revolute', 'continuous']:
                        mjcf_joint.set('type', 'hinge')
                    elif joint_type == 'prismatic':
                        mjcf_joint.set('type', 'slide')
                    
                    if axis_elem is not None:
                        mjcf_joint.set('axis', axis_elem.get('xyz'))
                    
                    if limit_elem is not None:
                        if limit_elem.get('lower') is not None:
                            mjcf_joint.set('range', f"{limit_elem.get('lower')} {limit_elem.get('upper')}")
                        else:
                            # For continuous joints, no limits
                            mjcf_joint.set('limited', 'false')
                    
                    # Add damping and stiffness if available
                    mjcf_joint.set('damping', '1')
                    mjcf_joint.set('stiffness', '0')
                
                # Process inertial properties
                inertial = child_link.find('inertial')
                if inertial is not None:
                    origin = inertial.find('origin')
                    mass = inertial.find('mass')
                    inertia = inertial.find('inertia')
                    
                    if mass is not None:
                        geom = ET.SubElement(child_body, 'geom')
                        geom.set('type', 'capsule')  # Default to capsule
                        geom.set('mass', mass.get('value', '0.01'))
                        
                        # Note: We're simplifying the geometry significantly here
                        # In a real conversion, you'd want to map URDF geometries to appropriate MuJoCo geometries
                        
                # Process visual and collision geometries
                process_geometry(child_link, child_body, 'visual')
                process_geometry(child_link, child_body, 'collision')
                
                # Recursively process children
                process_links_and_joints(urdf_root, child_body, child_link_name)


def process_geometry(link, body, geom_type):
    """Process visual or collision geometry from URDF to MJCF"""
    for geom_element in link.findall(geom_type):
        geometry = geom_element.find('geometry')
        if geometry is not None:
            # Handle different geometry types
            mesh_elem = geometry.find('mesh')
            if mesh_elem is not None:
                mesh_filename = mesh_elem.get('filename')
                geom = ET.SubElement(body, 'geom')
                geom.set('type', 'mesh')
                geom.set('mesh', os.path.basename(mesh_filename).replace('../meshes/', '').replace('.STL', ''))
                
                # Apply material if available
                material = geom_element.find('material')
                if material is not None:
                    color = material.find('color')
                    if color is not None:
                        geom.set('rgba', color.get('rgba'))


def indent_xml(elem, level=0):
    """Add indentation to XML for readability"""
    i = "\n" + level*"  "
    if len(elem):
        if not elem.text or not elem.text.strip():
            elem.text = i + "  "
        if not elem.tail or not elem.tail.strip():
            elem.tail = i
        for elem in elem:
            indent_xml(elem, level+1)
        if not elem.tail or not elem.tail.strip():
            elem.tail = i
    else:
        if level and (not elem.tail or not elem.tail.strip()):
            elem.tail = i


def main():
    parser = argparse.ArgumentParser(description='Convert URDF to MJCF format for MuJoCo')
    parser.add_argument('input', help='Input URDF file path')
    parser.add_argument('-o', '--output', help='Output MJCF file path (optional)')
    
    args = parser.parse_args()
    
    if not os.path.exists(args.input):
        print(f"Error: Input file '{args.input}' does not exist.")
        return 1
    
    if not args.input.endswith('.urdf'):
        print(f"Error: Input file must be a URDF file.")
        return 1
    
    convert_urdf_to_mjcf(args.input, args.output)
    return 0


if __name__ == '__main__':
    main()