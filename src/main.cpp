#include <iostream>
#include <string>
#include <filesystem>

class PPM_Image
{
public:
    PPM_Image(int w, int h, std::string_view outPath)
        : m_w(w), m_h(h), m_path(outPath)
    {
    }

    const char *GetPath() const
    {
        return m_path.c_str();
    }

    bool Generate(bool overwriteExisting = false)
    {
        if (std::filesystem::exists(m_path) && overwriteExisting)
        {
            std::filesystem::remove(m_path);
        }

        FILE *f = fopen(m_path.c_str(), "wb");
        if (!f)
            return false;

        fprintf(f, "P6\n");
        fprintf(f, "%d %d\n", m_w, m_h);
        fprintf(f, "%d\n", MAXVAL);

        for (size_t x = 0; x < m_w; x++)
        {
            for (size_t y = 0; y < m_h; y++)
            {
                fputc(0xFF, f);
                fputc(0x00, f);
                fputc(0x00, f);
            }
        }

        fclose(f);

        return true;
    }

    ~PPM_Image(){
        m_path.clear();
    }

private:
    std::string m_path;
    int m_w, m_h;
    const int MAXVAL = 255;
};

int main(int argc, char **argv)
{
    PPM_Image myImg{16*60, 9*60, "image.ppm"};
    auto res = myImg.Generate(true);
    if (res)
    {
        printf("Generated image: %s\n", myImg.GetPath());
    }
    return 0;
}
