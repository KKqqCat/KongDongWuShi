#pragma once
#define resources_manager ResourcesManager::get_instance()

#include "atlas.h"
#include <string>
#include <unordered_map>

class ResourcesManager
{
public:
	static ResourcesManager* get_instance();

	void load();
	Atlas* find_altas(const std::string& id) const;
	IMAGE* find_image(const std::string& id) const;

private:
	static ResourcesManager* instance;

	std::unordered_map<std::string, Atlas*> atlas_pool;
	std::unordered_map<std::string, IMAGE*> image_pool;
	
private:
	ResourcesManager();
	~ResourcesManager();

	ResourcesManager(const ResourcesManager& obj) = delete;
	ResourcesManager(ResourcesManager&& obj) = delete;

	void flip_image(IMAGE* src_image, IMAGE* dst_image, int num_h = 1);
	void flip_image(const std::string& src_id, const std::string& dst_id, int num_h = 1);
	void flip_atlas(const std::string& src_id, const std::string dst_id);
};

struct ImageResInfo
{
	std::string id;
	LPCTSTR path;
};

struct AtlasResInfo
{
	std::string id;
	LPCTSTR path;
	int num_frame = 0;
};