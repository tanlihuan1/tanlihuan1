#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <map>

class ResourceManager {
public:
    static ResourceManager& getInstance();
    
    // Textures
    sf::Texture& getTexture(const std::string& name);
    void loadTexture(const std::string& name, const std::string& filename);
    
    // Fonts
    sf::Font& getFont(const std::string& name);
    void loadFont(const std::string& name, const std::string& filename);
    
    // Sounds
    sf::SoundBuffer& getSoundBuffer(const std::string& name);
    void loadSound(const std::string& name, const std::string& filename);
    
private:
    ResourceManager() = default;
    ~ResourceManager() = default;
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;
    
    std::map<std::string, sf::Texture> textures;
    std::map<std::string, sf::Font> fonts;
    std::map<std::string, sf::SoundBuffer> sounds;
};
